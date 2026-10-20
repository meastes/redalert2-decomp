extern "C" double global_6ead70_79a700_f64;
extern "C" double global_6ead70_79a6f8_f64;
extern "C" double global_6ead70_ac0b80_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6ead70(double);
extern "C" void __cdecl recover_6ead70() { double value = pow(global_6ead70_79a700_f64, global_6ead70_79a6f8_f64); global_6ead70_ac0b80_f64 = math_6ead70(value + value); }
