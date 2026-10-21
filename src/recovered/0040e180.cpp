// Ghidra seed for 0x0040e180. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_0040e180 {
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


struct Owner_0040e180 { void FUN_0040e180(int param_2); };

void Owner_0040e180::FUN_0040e180(int param_2)
{
    int param_1 = (int)this;
  undefined4 uVar1;
  
  if (((param_2 != 0) && (*(int *)(param_2 + 4) != 0)) && (*(int *)(param_2 + 8) != 0)) {
    *(int *)(*(int *)(param_2 + 8) + 4) = *(int *)(param_2 + 4);
    *(undefined4 *)(*(int *)(param_2 + 4) + 8) = *(undefined4 *)(param_2 + 8);
    *(undefined4 *)(param_2 + 8) = 0;
    *(undefined4 *)(param_2 + 4) = 0;
  }
  uVar1 = (undefined4)(*(undefined4 *)(param_1 + 4));
  *(int *)(param_2 + 8) = param_1;
  *(undefined4 *)(param_2 + 4) = uVar1;
  if (*(int *)(param_1 + 4) != 0) {
    *(int *)(*(int *)(param_1 + 4) + 8) = param_2;
  }
  *(int *)(param_1 + 4) = param_2;
  return;
}

}  // namespace
