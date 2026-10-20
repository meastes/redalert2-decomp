extern "C" double global_4cec20_79a700_f64;
extern "C" double global_4cec20_79a6f8_f64;
extern "C" double global_4cec20_865f88_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4cec20(double);
extern "C" void __cdecl recover_4cec20() { double value = pow(global_4cec20_79a700_f64, global_4cec20_79a6f8_f64); global_4cec20_865f88_f64 = math_4cec20(value + value); }
