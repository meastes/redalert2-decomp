extern "C" double global_531360_79a700_f64;
extern "C" double global_531360_79a6f8_f64;
extern "C" double global_531360_a6e468_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_531360(double);
extern "C" void __cdecl recover_531360() { double value = pow(global_531360_79a700_f64, global_531360_79a6f8_f64); global_531360_a6e468_f64 = math_531360(value + value); }
