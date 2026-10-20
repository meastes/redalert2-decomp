extern "C" double global_4c26c0_79a700_f64;
extern "C" double global_4c26c0_79a6f8_f64;
extern "C" double global_4c26c0_865f08_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4c26c0(double);
extern "C" void __cdecl recover_4c26c0() { double value = pow(global_4c26c0_79a700_f64, global_4c26c0_79a6f8_f64); global_4c26c0_865f08_f64 = math_4c26c0(value + value); }
