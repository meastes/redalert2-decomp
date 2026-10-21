// Ghidra seed for 0x006acb40. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_006acb40 {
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


struct Owner_006acb40 { int FUN_006acb40(int *param_2); };

int Owner_006acb40::FUN_006acb40(int *param_2)
{
    int param_1 = (int)this;
  int *piVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0xc) == '\0') {
    return 0;
  }
  iVar2 = (int)(0);
  if (0 < *(int *)(param_1 + 8)) {
    piVar1 = (int *)(*(int **)(param_1 + 4));
    do {
      if (((((char)piVar1[4] == (char)param_2[4]) && (*piVar1 == *param_2)) &&
          (piVar1[1] == param_2[1])) && ((piVar1[2] == param_2[2] && (piVar1[3] == param_2[3])))) {
        return iVar2;
      }
      iVar2 = (int)(iVar2 + 1);
      piVar1 = (int *)(piVar1 + 5);
    } while (iVar2 < *(int *)(param_1 + 8));
  }
  return -1;
}

}  // namespace
