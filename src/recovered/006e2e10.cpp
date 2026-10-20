extern "C" double global_6e2e10_79a700_f64;
extern "C" double global_6e2e10_79a6f8_f64;
extern "C" double global_6e2e10_ac0370_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6e2e10(double);
extern "C" void __cdecl recover_6e2e10() { double value = pow(global_6e2e10_79a700_f64, global_6e2e10_79a6f8_f64); global_6e2e10_ac0370_f64 = math_6e2e10(value + value); }
