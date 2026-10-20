extern "C" double global_40e3c0_79a700_f64;
extern "C" double global_40e3c0_79a6f8_f64;
extern "C" double global_40e3c0_8398d8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40e3c0(double);
extern "C" void __cdecl recover_40e3c0() { double value = pow(global_40e3c0_79a700_f64, global_40e3c0_79a6f8_f64); global_40e3c0_8398d8_f64 = math_40e3c0(value + value); }
