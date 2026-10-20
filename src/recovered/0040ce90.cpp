extern "C" double global_40ce90_79a700_f64;
extern "C" double global_40ce90_79a6f8_f64;
extern "C" double global_40ce90_8324a8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40ce90(double);
extern "C" void __cdecl recover_40ce90() { double value = pow(global_40ce90_79a700_f64, global_40ce90_79a6f8_f64); global_40ce90_8324a8_f64 = math_40ce90(value + value); }
