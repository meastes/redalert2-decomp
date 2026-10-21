// Ghidra seed for 0x0044d320. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_0044d320 {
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


void __fastcall FUN_0044d320(int param_1)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  *(undefined1 *)(param_1 + 0x530) = 0;
  iVar2 = (int)(0);
  piVar3 = (int *)(param_1 + 0x454);
  do {
    if ((*(char *)(*(int *)(param_1 + 0x418) + 0xd14 + iVar2) != '\0') &&
       (iVar1 = *piVar3, iVar1 != 0)) {
      *(undefined1 *)(iVar1 + 0x102) = 1;
      *(undefined1 *)(iVar1 + 0x103) = 0;
      *(undefined4 *)(iVar1 + 0x104) = *(undefined4 *)(iVar1 + 0x98);
      *(undefined1 *)(iVar1 + 0x101) = 1;
    }
    iVar2 = (int)(iVar2 + 0x44);
    piVar3 = (int *)(piVar3 + 1);
  } while (iVar2 < 0x4c8);
  return;
}

}  // namespace
