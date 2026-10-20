extern "C" double global_6ef9f0_79a700_f64;
extern "C" double global_6ef9f0_79a6f8_f64;
extern "C" double global_6ef9f0_ac0f18_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6ef9f0(double);
extern "C" void __cdecl recover_6ef9f0() { double value = pow(global_6ef9f0_79a700_f64, global_6ef9f0_79a6f8_f64); global_6ef9f0_ac0f18_f64 = math_6ef9f0(value + value); }
