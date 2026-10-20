extern "C" double global_6ec3a0_79a700_f64;
extern "C" double global_6ec3a0_79a6f8_f64;
extern "C" double global_6ec3a0_ac0c78_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6ec3a0(double);
extern "C" void __cdecl recover_6ec3a0() { double value = pow(global_6ec3a0_79a700_f64, global_6ec3a0_79a6f8_f64); global_6ec3a0_ac0c78_f64 = math_6ec3a0(value + value); }
