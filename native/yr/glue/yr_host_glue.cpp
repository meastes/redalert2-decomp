// The RA2 game's hooks the shared host and port call (native/platform/sdl/main.cpp,
// native/port/src/user32.cpp), for yr-native (lanes Y1, Y2). The YR globals' table is generated
// (native/yr/tools/yr_data.py); there are no RA2 self-tests or launcher names here.
#include <stdint.h>
#include <mach-o/getsect.h>
#include <mach-o/ldsyms.h>
#include <stdio.h>
extern "C" {
// The game this process runs, for the port (original_image.cpp: gamemd.exe and its build check).
int ra2port_game_yr(void) { return 1; }
int ra2_native_draw_selftest(void) { return 2; }
int ra2_native_vqa_selftest(void) { return 2; }
// The launcher handshake names the RA2 game.exe stores (main.cpp: the app makes the mutex the
// launcher waits for); YR's are in gamemd.exe (stage 2 reads them).
char const launch_mutex_name_007d515c[] = "48BC11BD-C4D7-466b-8A31-C6ABBAD47B3E";
}
char const launcher_event_007d51f0[] = "";
char const launcher_expected_message_007d52b8[] = "";
// After the port has filled the YR globals from gamemd.exe (main.cpp, before WinMain): the YR
// units' static initialisers, which defer_initializers.py took out of dyld's list, in link order
// (the units' order), as the original's _initterm ran them with its data in place.
void ra2_native_original_records()
{
    unsigned long size = 0;
    uint8_t *start = getsectiondata(&_mh_execute_header, "__DATA", "__yr_init_func", &size);
    typedef void (*Initialiser)(void);
    Initialiser *list = (Initialiser *)start;
    unsigned long count = size / sizeof(Initialiser);
    for (unsigned long i = 0; i < count; ++i) list[i]();
    fprintf(stderr, "yr-native: %lu static initialisers run after the original data\n", count);
}
