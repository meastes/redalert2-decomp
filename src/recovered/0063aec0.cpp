extern "C" double global_63aec0_79a700_f64;
extern "C" double global_63aec0_79a6f8_f64;
extern "C" double global_63aec0_ab6710_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_63aec0(double);
extern "C" void __cdecl recover_63aec0() { double value = pow(global_63aec0_79a700_f64, global_63aec0_79a6f8_f64); global_63aec0_ab6710_f64 = math_63aec0(value + value); }
