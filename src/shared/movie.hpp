// Movie playback (unit 0x005A1470-0x005A1FBF): the VQA movie wrapper used
// by the free play/close functions, and the MovieHandle interface with its
// VQA and Bink implementations (RTTI names MovieHandle 0x007A6654,
// VQMovieHandle 0x007A6624, BinkMovieHandle 0x007A6684).
//
// The VQA player (0x0071Cxxx) and the Bink wrapper (0x0042FEE0-0x00430820)
// are outside this unit; their members are named after their addresses.
// Names of slots, fields and free functions are hypotheses from use.
#ifndef RA2_SHARED_MOVIE_HPP
#define RA2_SHARED_MOVIE_HPP

#include "shared/rect.hpp"
#include "shared/surface.hpp"

// The VQA player object (0x0071Cxxx; class name unknown).
class VQAClass {
public:
    ~VQAClass();                                           // 0x0071C8A0
    void Unknown_0071CBE0(int unknown1, int unknown2);     // 0x0071CBE0
    void Unknown_0071CC10(int unknown1, int unknown2, int unknown3);  // 0x0071CC10
    int Unknown_0071CC60(int unknown);                     // 0x0071CC60
    int Unknown_0071CCD0(int unknown1, int unknown2);      // 0x0071CCD0 (1 ends the loop)
    bool Unknown_0071CFC0(bool *unknown);                  // 0x0071CFC0
    void Unknown_0071D1A0();                               // 0x0071D1A0 (pause)
    void Unknown_0071D1E0();                               // 0x0071D1E0 (resume)
    void Unknown_0071D1F0();                               // 0x0071D1F0 (stop)
    void Unknown_0071D210();                               // 0x0071D210
    int Unknown_0071D300();                                // 0x0071D300 (width)
    int Unknown_0071D310();                                // 0x0071D310 (height)

    unsigned char unknown_000[0x548];
    bool unknown_548;                                      // +0x548
};

bool __fastcall VQA_Unknown_0071DBA0(int unknown);         // 0x0071DBA0

// Owned by the VQA movie at +0x48 (class unknown).
class VQAMovieCompanion {
public:
    ~VQAMovieCompanion();                                  // 0x0069B2A0
    void Unknown_0069B4F0(int unknown);                    // 0x0069B4F0
};

// The VQA movie wrapper (0x4C bytes).
class VQAMovie {
public:
    VQAMovie();                                            // 0x005A1710
    ~VQAMovie();                                           // 0x005A1760

    VQAClass *Player;        // +0x00
    int unknown_04;          // +0x04 (-1)
    Surface *FrameSurface;   // +0x08 decoded frames
    int Mode;                // +0x0C (1 and 2 select loop behaviour)
    int unknown_10;          // +0x10
    int unknown_14;          // +0x14 (negative: none)
    int unknown_18;          // +0x18
    int Repeats;             // +0x1C (1; negative: forever)
    int unknown_20;          // +0x20
    Rect Source;             // +0x24
    Rect Dest;               // +0x34 (client coordinates)
    bool unknown_44;         // +0x44
    bool Playing;            // +0x45
    VQAMovieCompanion *Companion;  // +0x48
};

extern VQAMovie *CurrentVQAMovie;                          // 0x00A710AC

void __fastcall VQA_Movie_Close(VQAMovie *movie);                                     // 0x005A1470
void __fastcall VQA_Movie_Play(VQAMovie *movie, bool hide, int theme, int unknown);  // 0x005A14D0
bool __fastcall VQA_Movie_Unknown_005A15F0(VQAMovie *movie, bool *unknown);          // 0x005A15F0
bool __fastcall VQA_Movie_Is_Playing();                                              // 0x005A1620
void __fastcall VQA_Movie_Pause(VQAMovie *movie);                                     // 0x005A1630
void __fastcall VQA_Movie_Resume(VQAMovie *movie);                                    // 0x005A1640
void __fastcall VQA_Movie_Blit();                                                     // 0x005A1650

// The Bink player wrapper (0x0042FEE0-0x00430820, 0x30 bytes).
struct BinkHandleSize {
    int Width;               // +0x00
    int Height;              // +0x04
};

class BinkClass {
public:
    BinkClass(char const *filename, Surface *surface);    // 0x0042FEA0
    ~BinkClass();                                          // 0x0042FEE0
    void Unknown_00430280(int x, int y);                   // 0x00430280
    int Unknown_004303A0(int unknown);                     // 0x004303A0
    int Unknown_004303C0();                                // 0x004303C0
    void Unknown_004303E0(int unknown);                    // 0x004303E0
    void Unknown_00430400(bool pause);                     // 0x00430400
    bool Unknown_00430420();                               // 0x00430420
    void Unknown_00430430();                               // 0x00430430
    void Unknown_004307E0();                               // 0x004307E0
    bool Unknown_00430800();                               // 0x00430800
    void Unknown_00430820();                               // 0x00430820

    int unknown_00;          // +0x00
    BinkHandleSize *Handle;  // +0x04
    unsigned char unknown_08[0x28];
};

class MovieHandle {
public:
    virtual ~MovieHandle();                                // slot 0 (0x005A1BA0)
    virtual bool Unknown_Slot1() = 0;                      // slot 1 (+0x04) next frame
    virtual void Unknown_Slot2() = 0;                      // slot 2 (+0x08)
    virtual void Pause(bool pause) = 0;                    // slot 3 (+0x0C)
    virtual void Play() = 0;                               // slot 4 (+0x10)
    virtual bool Is_Finished() = 0;                        // slot 5 (+0x14)
    virtual void Set_Position(int x, int y) = 0;          // slot 6 (+0x18)
    virtual int Unknown_Slot7(int unknown) = 0;            // slot 7 (+0x1C)
    virtual void Unknown_Slot8(int unknown) = 0;           // slot 8 (+0x20)
    virtual int Unknown_Slot9() = 0;                       // slot 9 (+0x24)
    virtual void Blit() = 0;                               // slot 10 (+0x28)

    // +0x00 vtable
    int unknown_04;          // +0x04
    int Width;               // +0x08
    int Height;              // +0x0C
};

class VQMovieHandle : public MovieHandle {
public:
    VQMovieHandle(VQAMovie *movie);                        // 0x005A17B0
    virtual ~VQMovieHandle();                              // 0x005A1A00 (??_G 0x005A1F00)
    virtual bool Unknown_Slot1();                          // 0x005A1860
    virtual void Unknown_Slot2();                          // 0x005A18A0
    virtual void Pause(bool pause);                        // 0x005A17F0
    virtual void Play();                                   // 0x005A1830
    virtual bool Is_Finished();                            // 0x005A1850
    virtual void Set_Position(int x, int y);              // 0x005A18B0
    virtual int Unknown_Slot7(int unknown);                // 0x005A1910
    virtual void Unknown_Slot8(int unknown);               // 0x005A18F0
    virtual int Unknown_Slot9();                           // 0x005A1930
    virtual void Blit();                                   // 0x005A1940

    VQAMovie *Movie;         // +0x10
    bool Finished;           // +0x14
};

class BinkMovieHandle : public MovieHandle {
public:
    BinkMovieHandle(BinkClass *bink);                      // 0x005A1A80
    virtual ~BinkMovieHandle();                            // 0x005A1B70 (??_G 0x005A1F80)
    virtual bool Unknown_Slot1();                          // 0x005A1AF0
    virtual void Unknown_Slot2();                          // 0x005A1B00
    virtual void Pause(bool pause);                        // 0x005A1AB0
    virtual void Play();                                   // 0x005A1AC0
    virtual bool Is_Finished();                            // 0x005A1AE0
    virtual void Set_Position(int x, int y);              // 0x005A1B10
    virtual int Unknown_Slot7(int unknown);                // 0x005A1B40
    virtual void Unknown_Slot8(int unknown);               // 0x005A1B30
    virtual int Unknown_Slot9();                           // 0x005A1B50
    virtual void Blit();                                   // 0x005A1B60

    BinkClass *Bink;         // +0x10
};

extern MovieHandle *CurrentMovieHandle;                    // 0x00A710B0

bool __fastcall Find_Movie_File(char const *name, char *found, int unused);           // 0x005A1BB0
MovieHandle *__fastcall Create_Movie_Handle(char const *name, Surface *surface, Rect const *area);  // 0x005A1D30
int __fastcall Is_Movie_Active();                                                   // 0x005A1ED0
void __fastcall Movie_Handle_Blit();                                                 // 0x005A1EF0

#endif
