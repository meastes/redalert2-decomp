// Ghidra seed for 0x005df660. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_005df660 {
// ---- Ghidra type names (seed scaffolding; replace with real types) ----
typedef unsigned char undefined, undefined1, byte, uchar;
typedef signed char sbyte;
typedef unsigned short undefined2, ushort, word, wchar16;
typedef unsigned int undefined3, undefined4, uint, uint3, dword, ulong;
typedef int int3;
typedef unsigned __int64 undefined8, ulonglong, qword;
typedef __int64 longlong;
typedef long double float10;
typedef int code(...);
typedef unsigned int UINT, DWORD, WPARAM, LPARAM, LRESULT;
typedef int BOOL;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef void *HWND, *HANDLE, *HINSTANCE, *HMODULE, *LPVOID, *HDC, *HKEY;
typedef char *LPSTR;
typedef const char *LPCSTR;
#define CONCAT11(a, b) ((ushort)(((uint)(uchar)(a) << 8) | (uchar)(b)))
#define CONCAT22(a, b) (((uint)(ushort)(a) << 16) | (ushort)(b))
#define CONCAT31(a, b) (((uint)(a) << 8) | (uchar)(b))
#define CONCAT13(a, b) (((uint)(uchar)(a) << 24) | ((uint)(b) & 0xffffff))
#define CONCAT44(a, b) (((ulonglong)(uint)(a) << 32) | (uint)(b))
#define SUB41(x, n) ((uchar)((uint)(x) >> (8 * (n))))
#define SUB42(x, n) ((ushort)((uint)(x) >> (8 * (n))))
#define SUB84(x, n) ((uint)((ulonglong)(x) >> (8 * (n))))
#define CARRY4(a, b) ((uint)(a) + (uint)(b) < (uint)(a))
#define ZEXT14(x) ((uint)(uchar)(x))
#define ZEXT24(x) ((uint)(ushort)(x))
#define SEXT14(x) ((int)(signed char)(x))
#define SEXT24(x) ((int)(short)(x))
// ----------------------------------------------------------------------


undefined1 __fastcall FUN_005df660(int param_1)
{
  if ((((((param_1 != 0x10c) && (param_1 != 0x94)) && (param_1 != 0xb6)) &&
       ((((param_1 != 0xa3 && (param_1 != 0x73)) &&
         ((param_1 != 0xd8 && ((param_1 != 0xbbb && (param_1 != 0xf5)))))) &&
        ((param_1 != 0x105 &&
         ((((param_1 != 0xe2 && (param_1 != 0xd5)) && (param_1 != 0x2b5)) &&
          ((param_1 != 0xb7 && (param_1 != 0x2b4)))))))))) &&
      ((((param_1 != 0x101 && ((param_1 != 0x129 && (param_1 != 0xbc7)))) && (param_1 != 0xbc6)) &&
       (((((((param_1 != 0xd7 && (param_1 != 0x108)) && (param_1 != 0xbc)) &&
           ((param_1 != 0xbd && (param_1 != 0xbb)))) &&
          ((param_1 != 0xb5 && ((param_1 != 0xbba && (param_1 != 0xff)))))) && (param_1 != 0xea)) &&
        (((param_1 != 0x6b && (param_1 != 0x100)) && (param_1 != 0x102)))))))) &&
     ((((((param_1 != 0xb8 && (param_1 != 0xd6)) &&
         ((param_1 != 0x103 && ((param_1 != 0x11f && (param_1 != 0x125)))))) && (param_1 != 0x115))
       && ((((((param_1 != 0x122 && (param_1 != 0x112)) && (param_1 != 0xe7)) &&
             (((param_1 != 0x116 && (param_1 != 0xc2)) &&
              ((param_1 != 0xc9 && ((param_1 != 0x11d && (param_1 != 0x11c)))))))) &&
            (param_1 != 0x113)) &&
           (((((param_1 != 0xfe && (param_1 != 0x109)) && (param_1 != 0x10f)) &&
             ((param_1 != 0x117 && (param_1 != 0x114)))) && (param_1 != 0xc3)))))) &&
      ((((param_1 != 0x124 && (param_1 != 0xe6)) &&
        ((param_1 != 0xf3 && (((param_1 != 0xf4 && (param_1 != 700)) && (param_1 != 0x11b)))))) &&
       (param_1 != 0x10e)))))) {
    return 0;
  }
  return 1;
}

}  // namespace
