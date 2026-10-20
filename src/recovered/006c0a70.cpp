extern "C" double global_6c0a70_79a700_f64;
extern "C" double global_6c0a70_79a6f8_f64;
extern "C" double global_6c0a70_ac0150_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6c0a70(double);
extern "C" void __cdecl recover_6c0a70() { double value = pow(global_6c0a70_79a700_f64, global_6c0a70_79a6f8_f64); global_6c0a70_ac0150_f64 = math_6c0a70(value + value); }
