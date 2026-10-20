extern "C" double global_6a20e0_79a700_f64;
extern "C" double global_6a20e0_79a6f8_f64;
extern "C" double global_6a20e0_abe4c0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6a20e0(double);
extern "C" void __cdecl recover_6a20e0() { double value = pow(global_6a20e0_79a700_f64, global_6a20e0_79a6f8_f64); global_6a20e0_abe4c0_f64 = math_6a20e0(value + value); }
