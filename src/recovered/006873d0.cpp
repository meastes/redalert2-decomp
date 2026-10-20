extern "C" double global_6873d0_79a700_f64;
extern "C" double global_6873d0_79a6f8_f64;
extern "C" double global_6873d0_abced0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6873d0(double);
extern "C" void __cdecl recover_6873d0() { double value = pow(global_6873d0_79a700_f64, global_6873d0_79a6f8_f64); global_6873d0_abced0_f64 = math_6873d0(value + value); }
