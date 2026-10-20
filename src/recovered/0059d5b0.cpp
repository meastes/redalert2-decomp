extern "C" double global_59d5b0_79a700_f64;
extern "C" double global_59d5b0_79a6f8_f64;
extern "C" double global_59d5b0_a70e28_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_59d5b0(double);
extern "C" void __cdecl recover_59d5b0() { double value = pow(global_59d5b0_79a700_f64, global_59d5b0_79a6f8_f64); global_59d5b0_a70e28_f64 = math_59d5b0(value + value); }
