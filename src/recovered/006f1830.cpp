extern "C" double global_6f1830_79a700_f64;
extern "C" double global_6f1830_79a6f8_f64;
extern "C" double global_6f1830_ac1038_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6f1830(double);
extern "C" void __cdecl recover_6f1830() { double value = pow(global_6f1830_79a700_f64, global_6f1830_79a6f8_f64); global_6f1830_ac1038_f64 = math_6f1830(value + value); }
