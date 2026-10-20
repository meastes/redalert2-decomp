extern "C" double global_7683d0_79a700_f64;
extern "C" double global_7683d0_79a6f8_f64;
extern "C" double global_7683d0_b2ad00_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_7683d0(double);
extern "C" void __cdecl recover_7683d0() { double value = pow(global_7683d0_79a700_f64, global_7683d0_79a6f8_f64); global_7683d0_b2ad00_f64 = math_7683d0(value + value); }
