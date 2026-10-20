extern "C" double global_6e4b90_79a700_f64;
extern "C" double global_6e4b90_79a6f8_f64;
extern "C" double global_6e4b90_ac03e8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6e4b90(double);
extern "C" void __cdecl recover_6e4b90() { double value = pow(global_6e4b90_79a700_f64, global_6e4b90_79a6f8_f64); global_6e4b90_ac03e8_f64 = math_6e4b90(value + value); }
