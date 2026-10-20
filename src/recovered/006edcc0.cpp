extern "C" double global_6edcc0_79a700_f64;
extern "C" double global_6edcc0_79a6f8_f64;
extern "C" double global_6edcc0_ac0e28_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6edcc0(double);
extern "C" void __cdecl recover_6edcc0() { double value = pow(global_6edcc0_79a700_f64, global_6edcc0_79a6f8_f64); global_6edcc0_ac0e28_f64 = math_6edcc0(value + value); }
