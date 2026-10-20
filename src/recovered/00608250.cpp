extern "C" double global_608250_79a700_f64;
extern "C" double global_608250_79a6f8_f64;
extern "C" double global_608250_a764c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_608250(double);
extern "C" void __cdecl recover_608250() { double value = pow(global_608250_79a700_f64, global_608250_79a6f8_f64); global_608250_a764c8_f64 = math_608250(value + value); }
