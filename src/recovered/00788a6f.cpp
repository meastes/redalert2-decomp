// Ghidra seed for 0x00788a6f. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_00788a6f {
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

extern undefined4  FUN_00788ad4(uint param_1, char *param_2, char *param_3);
extern undefined4  FUN_0078991e(void);
extern undefined4  FUN_00789927(void);
extern void  FUN_00791bfe(uint param_1);
extern void  FUN_00791c5d(uint param_1);
extern "C" undefined4 DAT_00b2b880;
extern "C" undefined4 DAT_00b2b980;

undefined4  FUN_00788a6f(uint param_1, undefined4 param_2, undefined4 param_3)
{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  if ((param_1 < DAT_00b2b980) &&
     ((*(byte *)((&DAT_00b2b880)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_00791bfe((uint)(param_1));
    uVar1 = (undefined4)(FUN_00788ad4((uint)(param_1), (char *)(param_2), (char *)(param_3)));
    FUN_00791c5d((uint)(param_1));
    return uVar1;
  }
  puVar2 = (undefined4 *)FUN_0078991e();
  *puVar2 = 9;
  puVar2 = (undefined4 *)FUN_00789927();
  *puVar2 = 0;
  return 0xffffffff;
}

}  // namespace
