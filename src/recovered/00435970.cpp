extern "C" double global_435970_79a700_f64;
extern "C" double global_435970_79a6f8_f64;
extern "C" double global_435970_84ebb0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_435970(double);
extern "C" void __cdecl recover_435970() { double value = pow(global_435970_79a700_f64, global_435970_79a6f8_f64); global_435970_84ebb0_f64 = math_435970(value + value); }
