extern "C" double global_511420_79a700_f64;
extern "C" double global_511420_79a6f8_f64;
extern "C" double global_511420_a41300_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_511420(double);
extern "C" void __cdecl recover_511420() { double value = pow(global_511420_79a700_f64, global_511420_79a6f8_f64); global_511420_a41300_f64 = math_511420(value + value); }
