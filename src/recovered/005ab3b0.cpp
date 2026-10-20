extern "C" double global_5ab3b0_79a700_f64;
extern "C" double global_5ab3b0_79a6f8_f64;
extern "C" double global_5ab3b0_a716b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5ab3b0(double);
extern "C" void __cdecl recover_5ab3b0() { double value = pow(global_5ab3b0_79a700_f64, global_5ab3b0_79a6f8_f64); global_5ab3b0_a716b0_f64 = math_5ab3b0(value + value); }
