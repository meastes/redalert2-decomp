extern "C" double global_63d8d0_79a700_f64;
extern "C" double global_63d8d0_79a6f8_f64;
extern "C" double global_63d8d0_ab6870_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_63d8d0(double);
extern "C" void __cdecl recover_63d8d0() { double value = pow(global_63d8d0_79a700_f64, global_63d8d0_79a6f8_f64); global_63d8d0_ab6870_f64 = math_63d8d0(value + value); }
