extern "C" double global_5b6a40_79a700_f64;
extern "C" double global_5b6a40_79a6f8_f64;
extern "C" double global_5b6a40_a719c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5b6a40(double);
extern "C" void __cdecl recover_5b6a40() { double value = pow(global_5b6a40_79a700_f64, global_5b6a40_79a6f8_f64); global_5b6a40_a719c8_f64 = math_5b6a40(value + value); }
