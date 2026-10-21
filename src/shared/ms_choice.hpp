// MSChoice.cpp ("D:\Ra2\MSChoice.cpp", 0x005AFEF0-0x005B2BBF): the map
// selection screen data read from MAPSEL.INI - stages, their text lines and
// clickable selections, the screen's animations and sound effects.
//
// Names: MapStage, MapSelection, MSTextEntry, MSAnimEntry and MSSfxEntry come
// from the RTTI of their DynamicVectorClass instances; MapSelect from the
// "MapSelect:" debug strings (hypothesis; the class has no vtable). Layouts
// from the constructors 0x005AFF10, 0x005B13D0, 0x005B14C0, 0x005B15B0 and
// the destructors 0x005AFFA0, 0x005B11B0. Method and member names other than
// the INI keys are hypotheses.
#ifndef RA2_SHARED_MS_CHOICE_HPP
#define RA2_SHARED_MS_CHOICE_HPP

#ifndef VECTOR_IMPLEMENT_ALL
#define VECTOR_IMPLEMENT_ALL
#endif
#include "shared/vector_class.hpp"
#include "shared/rect.hpp"
#include "shared/shape_file.hpp"
#include "shared/wstring.hpp"
#include "shared/wide_string.hpp"

// One text line of a stage: "x,y,unknown,text" (0x10 bytes).
class MSTextEntry {
public:
    MSTextEntry(WideString const &line);                // 0x005B13D0

    int X;                      // +0x00
    int Y;                      // +0x04
    int unknown_08;             // +0x08
    WideString Text;            // +0x0C
};

// One "name,a,b,c" animation line of the screen (0x10 bytes).
class MSAnimEntry {
public:
    MSAnimEntry(Wstring const &line);                   // 0x005B14C0

    Wstring Name;               // +0x00
    int unknown_04;             // +0x04
    int unknown_08;             // +0x08
    int unknown_0C;             // +0x0C
};

// One [Sounds] entry: key name, "file,volume%" (0x10 bytes).
class MSSfxEntry {
public:
    MSSfxEntry(Wstring const &name, Wstring const &line);   // 0x005B15B0
    ~MSSfxEntry();                                      // 0x005B16C0
    void Play();                                        // 0x005B16D0 empty in this build

    Wstring Name;               // +0x00
    bool unknown_04;            // +0x04
    int unknown_08;             // +0x08
    int Volume;                 // +0x0C 0..255 (255 unless given)
};

// A clickable choice on a stage (first members only).
class MapSelection {
public:
    Wstring Name;               // +0x00
    char Key;                   // +0x04
};

// One stage of the map selection (0x6C bytes from operator new).
class MapStage {
public:
    MapStage(Wstring const &section, Wstring const &unknown2);  // 0x005B0A20 (loads the stage)
    ~MapStage();                                        // 0x005B11B0

    MapSelection *Find_Selection(char const *name) const;   // 0x005B12D0 case-insensitive
    Wstring Selection_Name(char key) const;            // 0x005B1380

    Wstring Name;               // +0x00
    Wstring unknown_04;         // +0x04
    Wstring unknown_08;         // +0x08
    Wstring unknown_0C;         // +0x0C
    WideString unknown_10;      // +0x10
    int unknown_14;             // +0x14
    Wstring unknown_18[2];      // +0x18
    Wstring unknown_20;         // +0x20
    DynamicVectorClass<Point2D> Points;             // +0x24
    DynamicVectorClass<MSTextEntry *> Texts;        // +0x3C
    DynamicVectorClass<MapSelection *> Selections;  // +0x54
};

// The map selection screen (0x5C bytes).
class MapSelect {
public:
    MapSelect();                                        // 0x005AFF10
    ~MapSelect();                                       // 0x005AFFA0

    bool Load(Wstring const &section);                  // 0x005B0030 (MAPSEL.INI)
    void Clear();                                       // 0x005B0730
    MapStage *Find_Stage(Wstring const &name) const;    // 0x005B07F0 by Name
    MapStage *Find_Stage_04(Wstring const &name) const; // 0x005B08A0 by unknown_04
    MapStage *Get_Stage(unsigned short index) const;    // 0x005B0950
    int Stage_Index(MapStage *stage);                   // 0x005B0970
    MSSfxEntry *Find_Sound(Wstring const &name) const;  // 0x005B0980

    DynamicVectorClass<MapStage *> Stages;              // +0x00
    Rect TextRect;                                      // +0x18 default 0,0,640,400
    Wstring Palette;                                    // +0x28
    DynamicVectorClass<MSAnimEntry *> Anims;            // +0x2C
    DynamicVectorClass<MSSfxEntry *> Sounds;            // +0x44
};

int unknown_check_406f30();                     // 0x00406F30 sound available

#endif
