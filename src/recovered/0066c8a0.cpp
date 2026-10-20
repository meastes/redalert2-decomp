extern "C" double global_66c8a0_79a700_f64;
extern "C" double global_66c8a0_79a6f8_f64;
extern "C" double global_66c8a0_ab7168_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_66c8a0(double);
extern "C" void __cdecl recover_66c8a0() { double value = pow(global_66c8a0_79a700_f64, global_66c8a0_79a6f8_f64); global_66c8a0_ab7168_f64 = math_66c8a0(value + value); }
