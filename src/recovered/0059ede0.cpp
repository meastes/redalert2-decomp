extern "C" double global_59ede0_79a700_f64;
extern "C" double global_59ede0_79a6f8_f64;
extern "C" double global_59ede0_a70f40_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_59ede0(double);
extern "C" void __cdecl recover_59ede0() { double value = pow(global_59ede0_79a700_f64, global_59ede0_79a6f8_f64); global_59ede0_a70f40_f64 = math_59ede0(value + value); }
