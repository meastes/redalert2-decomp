extern "C" double global_69abd0_79a700_f64;
extern "C" double global_69abd0_79a6f8_f64;
extern "C" double global_69abd0_abd6e8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_69abd0(double);
extern "C" void __cdecl recover_69abd0() { double value = pow(global_69abd0_79a700_f64, global_69abd0_79a6f8_f64); global_69abd0_abd6e8_f64 = math_69abd0(value + value); }
