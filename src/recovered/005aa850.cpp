extern "C" double global_5aa850_79a700_f64;
extern "C" double global_5aa850_79a6f8_f64;
extern "C" double global_5aa850_a71630_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5aa850(double);
extern "C" void __cdecl recover_5aa850() { double value = pow(global_5aa850_79a700_f64, global_5aa850_79a6f8_f64); global_5aa850_a71630_f64 = math_5aa850(value + value); }
