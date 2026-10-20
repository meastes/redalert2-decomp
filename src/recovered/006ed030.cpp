extern "C" double global_6ed030_79a700_f64;
extern "C" double global_6ed030_79a6f8_f64;
extern "C" double global_6ed030_ac0db0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6ed030(double);
extern "C" void __cdecl recover_6ed030() { double value = pow(global_6ed030_79a700_f64, global_6ed030_79a6f8_f64); global_6ed030_ac0db0_f64 = math_6ed030(value + value); }
