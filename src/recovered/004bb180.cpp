extern "C" double global_4bb180_79a700_f64;
extern "C" double global_4bb180_79a6f8_f64;
extern "C" double global_4bb180_865ce0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4bb180(double);
extern "C" void __cdecl recover_4bb180() { double value = pow(global_4bb180_79a700_f64, global_4bb180_79a6f8_f64); global_4bb180_865ce0_f64 = math_4bb180(value + value); }
