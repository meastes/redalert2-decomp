extern "C" double global_4aa2d0_79a700_f64;
extern "C" double global_4aa2d0_79a6f8_f64;
extern "C" double global_4aa2d0_852b58_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4aa2d0(double);
extern "C" void __cdecl recover_4aa2d0() { double value = pow(global_4aa2d0_79a700_f64, global_4aa2d0_79a6f8_f64); global_4aa2d0_852b58_f64 = math_4aa2d0(value + value); }
