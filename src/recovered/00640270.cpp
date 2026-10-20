extern "C" double global_640270_79a700_f64;
extern "C" double global_640270_79a6f8_f64;
extern "C" double global_640270_ab6d98_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_640270(double);
extern "C" void __cdecl recover_640270() { double value = pow(global_640270_79a700_f64, global_640270_79a6f8_f64); global_640270_ab6d98_f64 = math_640270(value + value); }
