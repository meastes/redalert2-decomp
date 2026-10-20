extern "C" double global_494340_79a700_f64;
extern "C" double global_494340_79a6f8_f64;
extern "C" double global_494340_851c50_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_494340(double);
extern "C" void __cdecl recover_494340() { double value = pow(global_494340_79a700_f64, global_494340_79a6f8_f64); global_494340_851c50_f64 = math_494340(value + value); }
