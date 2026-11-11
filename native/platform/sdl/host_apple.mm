// SPDX-License-Identifier: GPL-3.0-or-later
// macOS and iOS implementations of the host's operating-system services
// (host_os.hpp). The only host file with Apple-only calls (Scout1247; the port's
// counterpart is port/src/os_apple.cpp). Objective-C++ with ARC; no SDL and no
// Win32 port headers here (both define BOOL).
#include "host_os.hpp"

#import <Foundation/Foundation.h>
#include <TargetConditionals.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ucontext.h>
#include <unistd.h>
#include <limits.h>

#if TARGET_OS_OSX
#import <AppKit/AppKit.h>
#include <mach-o/dyld.h>
#elif TARGET_OS_IOS
#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <AVFAudio/AVFAudio.h>
#include <mach/mach.h>
#include <stdio.h>
#endif

namespace hostos {

bool fault_pc(void *context, uintptr_t *pc)
{
    if (!context) return false;
#if defined(__arm64__)
    *pc = (uintptr_t)((ucontext_t *)context)->uc_mcontext->__ss.__pc;
    return true;
#elif defined(__x86_64__)
    *pc = (uintptr_t)((ucontext_t *)context)->uc_mcontext->__ss.__rip;
    return true;
#else
    return false;
#endif
}

void exclude_from_backup(const char *path)
{
#if TARGET_OS_IOS
    @autoreleasepool {
        NSURL *url = [NSURL fileURLWithPath:[NSString stringWithUTF8String:path]];
        NSError *error = nil;
        if (![url setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:&error])
            NSLog(@"host: cannot exclude %s from backups: %@", path, error);
    }
#else
    (void)path;
#endif
}

#if TARGET_OS_OSX
// ---- macOS -----------------------------------------------------------------

std::string executable_path()
{
    char buf[4096];
    uint32_t n = sizeof buf;
    if (_NSGetExecutablePath(buf, &n) != 0) return "";
    char real[PATH_MAX];
    return realpath(buf, real) ? real : buf;
}
// Launched as RA2.app's executable (Contents/MacOS/).
bool launched_as_app() { return executable_path().find(".app/Contents/MacOS/") != std::string::npos; }

// $HOME, not NSHomeDirectory: test runs give each launch its own HOME
// (packaging/README.md "For testing").
static std::string home()
{
    const char *h = getenv("HOME");
    return h && *h ? h : "/tmp";
}
std::string settings_dir() { return home() + "/Library/Application Support/RA2Native"; }
std::string game_write_dir() { return settings_dir() + "/Game"; }
std::string log_dir() { return home() + "/Library/Logs/RA2Native"; }

// A fresh process (a signal handler cannot run Cocoa): fork and exec this
// executable as the crash dialog.
bool start_crash_report(const char *self, const char *log)
{
    pid_t child = fork();
    if (child == 0) {
        execl(self, self, "--crash-report", log && *log ? log : "-", (char *)nullptr);
        _exit(1);
    }
    return child > 0;
}
bool crash_report_at_next_start() { return false; }

void reveal_file(const char *path)
{
    @autoreleasepool {
        NSURL *url = [NSURL fileURLWithPath:[NSString stringWithUTF8String:path]];
        [[NSWorkspace sharedWorkspace] activateFileViewerSelectingURLs:@[url]];
    }
}

// RA2_NATIVE_NSEVENT_KEYS (test scaffolding, Scout1223): AppKit events posted into
// the application's own queue take the real keyboard's and mouse's path
// (NSApplication sendEvent, SDL's key handling and text input) without the
// Accessibility permission that posting system-wide events needs.
bool post_system_click(void *native_window, double x, double y)
{
    NSWindow *window = (__bridge NSWindow *)native_window;
    if (!window) return false;
    // Window coordinates: the origin at the bottom left of the content.
    NSPoint at = NSMakePoint(x, window.contentView.frame.size.height - y);
    static const NSEventType types[3] = {NSEventTypeMouseMoved, NSEventTypeLeftMouseDown, NSEventTypeLeftMouseUp};
    for (int step = 0; step < 3; ++step) {
        NSEvent *ev = [NSEvent mouseEventWithType:types[step] location:at modifierFlags:0 timestamp:0
                                     windowNumber:window.windowNumber context:nil eventNumber:0
                                       clickCount:step ? 1 : 0 pressure:step == 1 ? 1.0f : 0.0f];
        if (ev) [NSApp postEvent:ev atStart:NO];
    }
    return true;
}

bool post_system_keys(void *native_window, const char *text)
{
    NSWindow *window = (__bridge NSWindow *)native_window;
    if (!window) return false;
    static const char letters[] = "asdfhgzxcv?bqweryt";   // macOS virtual key codes 0-17
    for (const char *p = text; *p; ++p) {
        char c = *p;
        unsigned short code = 0;
        char chars[2] = {c, 0};
        if (c == '<') { code = 51; chars[0] = 0x7F; }
        else if (c == '|') { code = 36; chars[0] = '\r'; }   // Return (Scout1231: the in-game chat line)
        else if (const char *at = strchr(letters, c)) code = (unsigned short)(at - letters);
        else continue;
        NSString *str = [NSString stringWithUTF8String:chars];
        for (int up = 0; up < 2; ++up) {
            NSEvent *ev = [NSEvent keyEventWithType:up ? NSEventTypeKeyUp : NSEventTypeKeyDown location:NSMakePoint(10, 10)
                                      modifierFlags:0 timestamp:0 windowNumber:window.windowNumber context:nil
                                         characters:str charactersIgnoringModifiers:str isARepeat:NO keyCode:code];
            if (ev) [NSApp postEvent:ev atStart:NO];
        }
    }
    return true;
}

bool pick_import_folder(void *, void (*)(void *, const char *), void *) { return false; }
bool imports_game_files() { return false; }
bool usable_rect(void *, Rect *) { return false; }
void watch_audio_interruptions(void (*)(bool)) {}
std::string device_report() { return ""; }

#elif TARGET_OS_IOS
// ---- iOS -------------------------------------------------------------------

std::string executable_path()
{
    @autoreleasepool {
        NSString *path = NSBundle.mainBundle.executablePath;
        return path ? path.UTF8String : "";
    }
}
bool launched_as_app() { return true; }

static std::string user_dir(NSSearchPathDirectory which, const char *below)
{
    @autoreleasepool {
        NSString *base = NSSearchPathForDirectoriesInDomains(which, NSUserDomainMask, YES).firstObject;
        std::string path = base ? base.UTF8String : (std::string(getenv("HOME") ? getenv("HOME") : "/tmp") + "/Library");
        return below && *below ? path + "/" + below : path;
    }
}
std::string settings_dir() { return user_dir(NSApplicationSupportDirectory, "RA2Native"); }
std::string game_write_dir() { return user_dir(NSDocumentDirectory, "Game"); }
std::string log_dir() { return user_dir(NSLibraryDirectory, "Logs/RA2Native"); }

// No other processes on iOS: the next start shows the report.
bool start_crash_report(const char *, const char *) { return false; }
bool crash_report_at_next_start() { return true; }
void reveal_file(const char *) {}

bool post_system_click(void *, double, double) { return false; }
bool post_system_keys(void *, const char *) { return false; }
bool imports_game_files() { return true; }

}  // namespace hostos

@interface RA2ImportPicker : NSObject <UIDocumentPickerDelegate>
@property(nonatomic, strong) UIDocumentPickerViewController *controller;
@property(nonatomic) void (*done)(void *, const char *);
@property(nonatomic) void *user;
@end

namespace {
RA2ImportPicker *active_picker = nil;
}

@implementation RA2ImportPicker
- (void)finish:(const char *)path
{
    RA2ImportPicker *keep = self;
    active_picker = nil;
    if (keep.done) keep.done(keep.user, path ? path : "");
}
- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller
{
    [self finish:nullptr];
}
- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls
{
    NSURL *url = urls.firstObject;
    if (!url) { [self finish:nullptr]; return; }
    // The chosen folder is readable inside its security scope and the file
    // provider's read coordination: the callback copies it before both end.
    BOOL scoped = [url startAccessingSecurityScopedResource];
    NSFileCoordinator *coordinator = [[NSFileCoordinator alloc] initWithFilePresenter:nil];
    NSError *error = nil;
    __block bool called = false;
    [coordinator coordinateReadingItemAtURL:url options:0 error:&error byAccessor:^(NSURL *readable) {
        called = true;
        [self finish:readable.path.UTF8String];
    }];
    if (!called) {
        NSLog(@"host: import folder not readable: %@", error);
        [self finish:nullptr];
    }
    if (scoped) [url stopAccessingSecurityScopedResource];
}
@end

namespace hostos {

// The largest rectangle of `area` that avoids `obstacle`: the area itself when
// they do not meet, else the biggest of the four strips beside the obstacle
// (landscape strips first when sizes tie).
static CGRect clear_of(CGRect area, CGRect obstacle)
{
    CGRect cut = CGRectIntersection(area, obstacle);
    if (CGRectIsNull(cut) || CGRectIsEmpty(cut)) return area;
    CGRect strips[4] = {
        CGRectMake(area.origin.x, area.origin.y, CGRectGetMinX(cut) - area.origin.x, area.size.height),   // left
        CGRectMake(CGRectGetMaxX(cut), area.origin.y, CGRectGetMaxX(area) - CGRectGetMaxX(cut), area.size.height),   // right
        CGRectMake(area.origin.x, area.origin.y, area.size.width, CGRectGetMinY(cut) - area.origin.y),    // above
        CGRectMake(area.origin.x, CGRectGetMaxY(cut), area.size.width, CGRectGetMaxY(area) - CGRectGetMaxY(cut)),   // below
    };
    CGRect best = CGRectZero;
    for (CGRect r : strips) {
        if (r.size.width <= 0 || r.size.height <= 0) continue;
        double a = r.size.width * r.size.height, b = best.size.width * best.size.height;
        if (a > b || (a == b && r.size.width >= r.size.height)) best = r;
    }
    return best;
}

bool usable_rect(void *native_window, Rect *out)
{
    UIWindow *window = (__bridge UIWindow *)native_window;
    UIView *view = window.rootViewController.view;
    if (!view) return false;
    CGRect area = UIEdgeInsetsInsetRect(view.bounds, view.safeAreaInsets);
    if (@available(iOS 27.1, *)) {
        for (UIViewReservedRegionKind *kind in @[[UIViewReservedRegionKind occlusionRegionKind], [UIViewReservedRegionKind divisionRegionKind]])
            for (UIViewReservedRegion *region in [view reservedRegionsOfKind:kind])
                if (region.active) area = clear_of(area, region.frame);
    }
    CGRect in_window = [view convertRect:area toView:nil];
    *out = Rect{in_window.origin.x, in_window.origin.y, in_window.size.width, in_window.size.height};
    return true;
}

std::string device_report()
{
    task_vm_info_data_t info = {};
    mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
    unsigned long long footprint = task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&info, &count) == KERN_SUCCESS ? info.phys_footprint : 0;
    const char *thermal = "unknown";
    switch (NSProcessInfo.processInfo.thermalState) {
    case NSProcessInfoThermalStateNominal: thermal = "nominal"; break;
    case NSProcessInfoThermalStateFair: thermal = "fair"; break;
    case NSProcessInfoThermalStateSerious: thermal = "serious"; break;
    case NSProcessInfoThermalStateCritical: thermal = "critical"; break;
    }
    char text[96];
    snprintf(text, sizeof text, "memory %llu MB, thermal %s", footprint >> 20, thermal);
    return text;
}

void watch_audio_interruptions(void (*callback)(bool))
{
    static id observer = nil;
    if (observer || !callback) return;
    observer = [NSNotificationCenter.defaultCenter addObserverForName:AVAudioSessionInterruptionNotification object:nil
                                                                 queue:NSOperationQueue.mainQueue usingBlock:^(NSNotification *note) {
        NSUInteger type = [note.userInfo[AVAudioSessionInterruptionTypeKey] unsignedIntegerValue];
        callback(type == AVAudioSessionInterruptionTypeBegan);
    }];
}

bool pick_import_folder(void *native_window, void (*done)(void *, const char *), void *user)
{
    UIWindow *window = (__bridge UIWindow *)native_window;
    UIViewController *parent = window.rootViewController;
    if (!parent || active_picker) return false;
    while (parent.presentedViewController) parent = parent.presentedViewController;
    RA2ImportPicker *picker = [RA2ImportPicker new];
    picker.done = done;
    picker.user = user;
    picker.controller = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[UTTypeFolder] asCopy:NO];
    picker.controller.delegate = picker;
    picker.controller.allowsMultipleSelection = NO;
    // SDL's view stays attached under the picker (Outpost 2's iOS host found the
    // root view resized after a sheet otherwise).
    picker.controller.modalPresentationStyle = UIModalPresentationOverFullScreen;
    active_picker = picker;
    [parent presentViewController:picker.controller animated:YES completion:nil];
    return true;
}

#endif

}  // namespace hostos
