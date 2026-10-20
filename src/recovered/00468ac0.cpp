extern "C" double global_468ac0_79a700_f64;
extern "C" double global_468ac0_79a6f8_f64;
extern "C" double global_468ac0_8506c0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_468ac0(double);
extern "C" void __cdecl recover_468ac0() { double value = pow(global_468ac0_79a700_f64, global_468ac0_79a6f8_f64); global_468ac0_8506c0_f64 = math_468ac0(value + value); }
