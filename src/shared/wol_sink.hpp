// The Westwood Online event sinks of WOnline.cpp ("D:\Ra2\wonline.cpp"):
// CNetUtilEventSink (vtable 0x007AF840) and CChatEventSink (0x007AF868)
// implement the WOL API's INetUtilEvent and IChatEvent; the ATL
// CComObject<...> wrappers (0x007AF73C, 0x007AF77C) supply IUnknown.
//
// Layout (constructors 0x0075D1F0, 0x0075DFE0): +0x00 the interface vtable,
// +0x04 the ATL reference count, +0x08 the ATL critical section
// (CComObjectRootEx<CComMultiThreadModel>; MSVC places the polymorphic base
// first). The ATL base is declared here only by layout (identified library
// code, ATL 3.0, not recovered as game source).
//
// Interface method names and parameters follow the WOL API (wolapi.idl)
// where the vtable order, the ret sizes and the debug strings agree;
// hypotheses otherwise.
#ifndef RA2_WOL_SINK_HPP
#define RA2_WOL_SINK_HPP

#include "shared/com_persist.hpp"
#include "shared/com_api.hpp"
#include "shared/win32_api.hpp"
#include "shared/string_table.hpp"
#include "shared/wstring.hpp"
#include "shared/wide_string.hpp"

void Debug_Printf(char const *format, ...);     // 0x004068F0
WIN32_IMPORT HWND WINAPI SetFocus(HWND window);

namespace WOL {
struct Server;
struct Update;
struct Channel;
struct User;
struct Ladder;

// A WOL user (only the members WOnline.cpp reads here).
struct User {
    unsigned int flags;                 // +0x00 (bit 0: hypothesis, an operator/self flag)
    char unknown_04[0x24 - 0x04];
    char name[1];                       // +0x24 (the nick name)
};

struct __declspec(novtable) INetUtilEvent : public IUnknown {
    virtual HRESULT __stdcall OnPing(HRESULT result, int time, unsigned long ip, int handle) = 0;
    virtual HRESULT __stdcall OnLadderList(HRESULT result, Ladder *list, int count, long timestamp, int keyrung) = 0;
    virtual HRESULT __stdcall OnGameresSent(HRESULT result) = 0;
    virtual HRESULT __stdcall OnNewNick(HRESULT result, char const *message, char const *nick, char const *pass) = 0;
    virtual HRESULT __stdcall OnAgeCheck(HRESULT result, int years, int consent) = 0;
    virtual HRESULT __stdcall OnWDTState(HRESULT result, unsigned char *state, int length) = 0;
};

struct __declspec(novtable) IDownloadEvent : public IUnknown {
    virtual HRESULT __stdcall OnEnd() = 0;
    virtual HRESULT __stdcall OnError(int error) = 0;
    virtual HRESULT __stdcall OnProgressUpdate(int bytes_read, int total_size, int time_taken, int time_left) = 0;
    virtual HRESULT __stdcall OnQueryResume() = 0;
};

struct __declspec(novtable) IChatEvent : public IUnknown {
    virtual HRESULT __stdcall OnServerList(HRESULT result, Server *servers) = 0;
    virtual HRESULT __stdcall OnUpdateList(HRESULT result, Update *updates) = 0;
    virtual HRESULT __stdcall OnServerError(HRESULT result, char const *message) = 0;
    virtual HRESULT __stdcall OnConnection(HRESULT result, char const *motd) = 0;
    virtual HRESULT __stdcall OnMessageOfTheDay(HRESULT result, char const *motd) = 0;
    virtual HRESULT __stdcall OnChannelList(HRESULT result, Channel *channels) = 0;
    virtual HRESULT __stdcall OnChannelCreate(HRESULT result, Channel *channel) = 0;
    virtual HRESULT __stdcall OnChannelJoin(HRESULT result, Channel *channel, User *user) = 0;
    virtual HRESULT __stdcall OnChannelLeave(HRESULT result, Channel *channel, User *user) = 0;
    virtual HRESULT __stdcall OnChannelTopic(HRESULT result, Channel *channel, char const *topic) = 0;
    virtual HRESULT __stdcall OnPrivateAction(HRESULT result, User *user, char const *action) = 0;
    virtual HRESULT __stdcall OnPublicAction(HRESULT result, Channel *channel, User *user, char const *action) = 0;
    virtual HRESULT __stdcall OnUserList(HRESULT result, Channel *channel, User *users) = 0;
    virtual HRESULT __stdcall OnPublicMessage(HRESULT result, Channel *channel, User *user, char const *message) = 0;
};
}

// The layout of ATL's CComObjectRootEx<CComMultiThreadModel> (identified
// library code; 0x1C bytes: reference count and critical section).
struct AtlRootLayout {
    long m_dwRef;                       // +0x04 in the sink
    char m_critsec[0x18];               // +0x08 CRITICAL_SECTION
};

class CNetUtilEventSink : public AtlRootLayout, public WOL::INetUtilEvent {
public:
    virtual HRESULT __stdcall OnPing(HRESULT result, int time, unsigned long ip, int handle);            // 0x0075DF30
    virtual HRESULT __stdcall OnLadderList(HRESULT result, WOL::Ladder *list, int count, long timestamp, int keyrung);  // 0x0075D330
    virtual HRESULT __stdcall OnGameresSent(HRESULT result);                                             // 0x0075D300
    virtual HRESULT __stdcall OnNewNick(HRESULT result, char const *message, char const *nick, char const *pass);  // 0x0075DBD0
    virtual HRESULT __stdcall OnAgeCheck(HRESULT result, int years, int consent);                        // 0x0075DEB0
    virtual HRESULT __stdcall OnWDTState(HRESULT result, unsigned char *state, int length);              // 0x0075D210
};

class CChatEventSink : public AtlRootLayout, public WOL::IChatEvent {
public:
    virtual HRESULT __stdcall OnServerList(HRESULT result, WOL::Server *servers);              // 0x0075E000
    virtual HRESULT __stdcall OnUpdateList(HRESULT result, WOL::Update *updates);              // 0x0075EA50
    virtual HRESULT __stdcall OnServerError(HRESULT result, char const *message);              // 0x0075EED0
    virtual HRESULT __stdcall OnConnection(HRESULT result, char const *motd);                  // 0x0075EF30
    virtual HRESULT __stdcall OnMessageOfTheDay(HRESULT result, char const *motd);             // 0x0075F290
    virtual HRESULT __stdcall OnChannelList(HRESULT result, WOL::Channel *channels);           // 0x00763C80
    virtual HRESULT __stdcall OnChannelCreate(HRESULT result, WOL::Channel *channel);          // 0x0075F330
    virtual HRESULT __stdcall OnChannelJoin(HRESULT result, WOL::Channel *channel, WOL::User *user);   // 0x0075F530
    virtual HRESULT __stdcall OnChannelLeave(HRESULT result, WOL::Channel *channel, WOL::User *user);  // 0x00760BD0
    virtual HRESULT __stdcall OnChannelTopic(HRESULT result, WOL::Channel *channel, char const *topic);  // 0x007646A0
    virtual HRESULT __stdcall OnPrivateAction(HRESULT result, WOL::User *user, char const *action);    // 0x00764360
    virtual HRESULT __stdcall OnPublicAction(HRESULT result, WOL::Channel *channel, WOL::User *user, char const *action);  // 0x00764500
    virtual HRESULT __stdcall OnUserList(HRESULT result, WOL::Channel *channel, WOL::User *users);     // 0x00760C00
    virtual HRESULT __stdcall OnPublicMessage(HRESULT result, WOL::Channel *channel, WOL::User *user, char const *message);  // 0x00762590
};

// The patch download sink (vtable of CComObject<CDownloadEventSink>
// 0x007AF9A4). Its methods follow the template instances at the end of
// WOnline.cpp, so they were inline in a class declared in the .cpp
// (hypothesis); here they are defined out of line.
class CDownloadEventSink : public AtlRootLayout, public WOL::IDownloadEvent {
public:
    virtual HRESULT __stdcall OnEnd();                                               // 0x007668D0
    virtual HRESULT __stdcall OnError(int error);                                    // 0x007668F0
    virtual HRESULT __stdcall OnProgressUpdate(int bytes_read, int total_size, int time_taken, int time_left);  // 0x00766910
    virtual HRESULT __stdcall OnQueryResume();                                       // 0x00766AA0
};
extern long unknown_b2acc8;             // 0x00B2ACC8 (time of the last progress text)
extern "C" long __cdecl time(long *timer);
WIN32_IMPORT LRESULT WINAPI SendDlgItemMessageA(HWND dialog, int id, UINT message, WPARAM wparam, LPARAM lparam);

// WOnline.cpp globals (names unknown; addresses evidenced).
extern int unknown_game_mode_a3d298;    // 0x00A3D298
extern int unknown_a3d2a4;              // 0x00A3D2A4 (1 or 2: an online session state)
extern int unknown_b2a7ec;              // 0x00B2A7EC
extern int unknown_b2ac0c;              // 0x00B2AC0C (the age-check result)
extern int unknown_b2ac6c;              // 0x00B2AC6C (years)
extern int unknown_b2ac70;              // 0x00B2AC70 (consent)
extern unsigned int unknown_b2abe0;     // 0x00B2ABE0 (pending-request bits; 0x100 age check)
extern bool unknown_b2abd9;             // 0x00B2ABD9
extern int unknown_b2a630;              // 0x00B2A630
extern int unknown_b2aaf8;              // 0x00B2AAF8 (successful pings)
extern int unknown_b26568;              // 0x00B26568 (pings received)
extern int unknown_b29828;              // 0x00B29828 (pings expected)
extern int unknown_b26898;              // 0x00B26898
extern int unknown_b299c0;              // 0x00B299C0

void __fastcall Unknown_00698D00(int arg);              // 0x00698D00
void *__fastcall Unknown_00735940(int id);              // 0x00735940 (a dialog by id)
void __fastcall Unknown_007357E0(void *dialog, int arg);    // 0x007357E0
HWND Unknown_00735B10();                                // 0x00735B10 (the current dialog window)
void Unknown_0075B590();                                // 0x0075B590
void Unknown_0075B2D0();                                // 0x0075B2D0
void __fastcall Unknown_0073FEE0(int arg1, bool arg2);  // 0x0073FEE0
void __fastcall Unknown_00741750(WOL::User *user);      // 0x00741750 (a user left the channel)
// Adds a formatted line to the chat display (hypothesis; 0x005C2C80).
void __cdecl Unknown_005C2C80(int color, wchar_t const *format, ...);
// Converts a narrow string into wide characters (0x006FA0C0; -1: to its end).
void __fastcall Unknown_006FA0C0(wchar_t *buffer, char const *text, int length);
extern int unknown_color_7a7360;        // 0x007A7360 (a chat colour)
extern int unknown_color_7a736c;        // 0x007A736C (private action colour)
extern int unknown_color_7a7370;        // 0x007A7370 (public action colour)
extern int unknown_color_7a7364;        // 0x007A7364 (public message colour)
extern int unknown_color_7a7374;        // 0x007A7374 (public message colour for users with flag bit 0)
void __fastcall Unknown_0075B910(char const *message, bool arg2);   // 0x0075B910 (in-game message)
extern int unknown_b2a7e8;              // 0x00B2A7E8
extern char unknown_name_a3d3a0[];      // 0x00A3D3A0 (the local nick name)
WideString __fastcall Wstring_To_Wide(Wstring const &string);  // 0x007711C0
extern "C" int __cdecl _stricmp(char const *left, char const *right);


extern "C" char *__cdecl _strdup(char const *string);
extern "C" char *__cdecl strtok(char *string, char const *delimiters);
extern "C" void __cdecl free(void *block);

#endif
