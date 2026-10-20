extern "C" double global_41ff40_79a700_f64;
extern "C" double global_41ff40_79a6f8_f64;
extern "C" double global_41ff40_84c6a8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_41ff40(double);
extern "C" void __cdecl recover_41ff40() { double value = pow(global_41ff40_79a700_f64, global_41ff40_79a6f8_f64); global_41ff40_84c6a8_f64 = math_41ff40(value + value); }
