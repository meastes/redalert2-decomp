extern "C" double global_66acd0_79a700_f64;
extern "C" double global_66acd0_79a6f8_f64;
extern "C" double global_66acd0_ab70f0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_66acd0(double);
extern "C" void __cdecl recover_66acd0() { double value = pow(global_66acd0_79a700_f64, global_66acd0_79a6f8_f64); global_66acd0_ab70f0_f64 = math_66acd0(value + value); }
