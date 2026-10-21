// Ghidra seed for 0x005900f0. Scratch candidate only: not recovered source.
// Iterate with tools/original_target/diff_candidate.py, then rename, type
// and promote through the normal acceptance path.
namespace seed_005900f0 {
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


struct Owner_005900f0 { void FUN_005900f0(float *param_2); };

void Owner_005900f0::FUN_005900f0(float *param_2)
{
    float * param_1 = (float *)this;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = (float)(*param_2);
  fVar4 = (float)(fVar1 * *param_1 + param_1[3]);
  param_1[3] = fVar4;
  fVar3 = (float)(fVar1 * param_1[4] + param_1[7]);
  param_1[7] = fVar3;
  fVar2 = (float)(fVar1 * param_1[8] + param_1[0xb]);
  param_1[0xb] = fVar2;
  fVar1 = (float)(param_2[1]);
  fVar4 = (float)(fVar1 * param_1[1] + fVar4);
  param_1[3] = fVar4;
  fVar3 = (float)(fVar1 * param_1[5] + fVar3);
  param_1[7] = fVar3;
  fVar2 = (float)(fVar1 * param_1[9] + fVar2);
  param_1[0xb] = fVar2;
  fVar1 = (float)(param_2[2]);
  param_1[3] = fVar1 * param_1[2] + fVar4;
  param_1[7] = fVar1 * param_1[6] + fVar3;
  param_1[0xb] = fVar1 * param_1[10] + fVar2;
  return;
}

}  // namespace
