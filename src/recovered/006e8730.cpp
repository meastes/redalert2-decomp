extern "C" double global_6e8730_79a700_f64;
extern "C" double global_6e8730_79a6f8_f64;
extern "C" double global_6e8730_ac0af0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6e8730(double);
extern "C" void __cdecl recover_6e8730() { double value = pow(global_6e8730_79a700_f64, global_6e8730_79a6f8_f64); global_6e8730_ac0af0_f64 = math_6e8730(value + value); }
