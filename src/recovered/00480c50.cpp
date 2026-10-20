extern "C" double global_480c50_79a700_f64;
extern "C" double global_480c50_79a6f8_f64;
extern "C" double global_480c50_850d30_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_480c50(double);
extern "C" void __cdecl recover_480c50() { double value = pow(global_480c50_79a700_f64, global_480c50_79a6f8_f64); global_480c50_850d30_f64 = math_480c50(value + value); }
