// Ghidra seed for 0x0071bd00. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_0071bd00 {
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

extern "C" undefined4 __cdecl operator_new(...);  // @ref _operator_new=00782017

struct Owner_0071bd00 { int FUN_0071bd00(int param_2, int param_3); };

int Owner_0071bd00::FUN_0071bd00(int param_2, int param_3)
{
    int param_1 = (int)this;
  void *pvVar1;
  
  if (param_2 == 0) {
    pvVar1 = (void *)(operator_new(0x300));
    *(void **)(param_1 + 0x10) = pvVar1;
    *(undefined4 *)(param_1 + 0x18) = 1;
  }
  else {
    *(int *)(param_1 + 0x10) = param_2;
    *(undefined4 *)(param_1 + 0x18) = 0;
  }
  if (param_3 == 0) {
    pvVar1 = (void *)(operator_new(0x8000));
    *(void **)(param_1 + 0x14) = pvVar1;
    *(undefined4 *)(param_1 + 0x1c) = 1;
    return param_1;
  }
  *(int *)(param_1 + 0x14) = param_3;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  return param_1;
}

}  // namespace
