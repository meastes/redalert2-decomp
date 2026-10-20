extern "C" double global_4b5c90_79a700_f64;
extern "C" double global_4b5c90_79a6f8_f64;
extern "C" double global_4b5c90_855b48_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4b5c90(double);
extern "C" void __cdecl recover_4b5c90() { double value = pow(global_4b5c90_79a700_f64, global_4b5c90_79a6f8_f64); global_4b5c90_855b48_f64 = math_4b5c90(value + value); }
