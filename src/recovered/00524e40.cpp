extern "C" double global_524e40_79a700_f64;
extern "C" double global_524e40_79a6f8_f64;
extern "C" double global_524e40_a524a8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_524e40(double);
extern "C" void __cdecl recover_524e40() { double value = pow(global_524e40_79a700_f64, global_524e40_79a6f8_f64); global_524e40_a524a8_f64 = math_524e40(value + value); }
