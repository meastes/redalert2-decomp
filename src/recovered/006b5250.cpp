extern "C" double global_6b5250_79a700_f64;
extern "C" double global_6b5250_79a6f8_f64;
extern "C" double global_6b5250_abff50_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6b5250(double);
extern "C" void __cdecl recover_6b5250() { double value = pow(global_6b5250_79a700_f64, global_6b5250_79a6f8_f64); global_6b5250_abff50_f64 = math_6b5250(value + value); }
