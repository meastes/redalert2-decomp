extern "C" double global_5a6e90_79a700_f64;
extern "C" double global_5a6e90_79a6f8_f64;
extern "C" double global_5a6e90_a71170_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5a6e90(double);
extern "C" void __cdecl recover_5a6e90() { double value = pow(global_5a6e90_79a700_f64, global_5a6e90_79a6f8_f64); global_5a6e90_a71170_f64 = math_5a6e90(value + value); }
