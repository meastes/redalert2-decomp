extern "C" double global_69edf0_79a700_f64;
extern "C" double global_69edf0_79a6f8_f64;
extern "C" double global_69edf0_abd810_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_69edf0(double);
extern "C" void __cdecl recover_69edf0() { double value = pow(global_69edf0_79a700_f64, global_69edf0_79a6f8_f64); global_69edf0_abd810_f64 = math_69edf0(value + value); }
