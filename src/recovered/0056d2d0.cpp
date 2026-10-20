extern "C" double global_56d2d0_79a700_f64;
extern "C" double global_56d2d0_79a6f8_f64;
extern "C" double global_56d2d0_a70098_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_56d2d0(double);
extern "C" void __cdecl recover_56d2d0() { double value = pow(global_56d2d0_79a700_f64, global_56d2d0_79a6f8_f64); global_56d2d0_a70098_f64 = math_56d2d0(value + value); }
