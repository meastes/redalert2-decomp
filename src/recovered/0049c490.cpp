// Ghidra seed for 0x0049c490. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_0049c490 {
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


struct Owner_0049c490 { void FUN_0049c490(undefined4 *param_2); };

void Owner_0049c490::FUN_0049c490(undefined4 *param_2)
{
    int param_1 = (int)this;
  if ((((*(char *)(param_1 + 0x11ac) == '\0') && (*(char *)(param_1 + 0x11ae) == '\0')) &&
      (*(char *)(param_1 + 0x11ad) == '\0')) &&
     ((*(int *)(param_1 + 0x11b4) == -1 && (*(int *)(param_1 + 0x11a4) == 0)))) {
    *(undefined1 *)(param_1 + 0x11cc) = 1;
    *(undefined4 *)(param_1 + 0x11d0) = *param_2;
    *(undefined4 *)(param_1 + 0x11d4) = param_2[1];
    *(undefined4 *)(param_1 + 0x11d8) = *param_2;
    *(undefined4 *)(param_1 + 0x11dc) = param_2[1];
  }
  return;
}

}  // namespace
