extern "C" double global_498780_79a700_f64;
extern "C" double global_498780_79a6f8_f64;
extern "C" double global_498780_852618_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_498780(double);
extern "C" void __cdecl recover_498780() { double value = pow(global_498780_79a700_f64, global_498780_79a6f8_f64); global_498780_852618_f64 = math_498780(value + value); }
