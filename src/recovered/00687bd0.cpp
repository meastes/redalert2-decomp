extern "C" double global_687bd0_79a700_f64;
extern "C" double global_687bd0_79a6f8_f64;
extern "C" double global_687bd0_abcf48_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_687bd0(double);
extern "C" void __cdecl recover_687bd0() { double value = pow(global_687bd0_79a700_f64, global_687bd0_79a6f8_f64); global_687bd0_abcf48_f64 = math_687bd0(value + value); }
