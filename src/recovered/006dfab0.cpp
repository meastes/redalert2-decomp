extern "C" double global_6dfab0_79a700_f64;
extern "C" double global_6dfab0_79a6f8_f64;
extern "C" double global_6dfab0_ac0268_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6dfab0(double);
extern "C" void __cdecl recover_6dfab0() { double value = pow(global_6dfab0_79a700_f64, global_6dfab0_79a6f8_f64); global_6dfab0_ac0268_f64 = math_6dfab0(value + value); }
