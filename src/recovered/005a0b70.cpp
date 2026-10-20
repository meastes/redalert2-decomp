extern "C" double global_5a0b70_79a700_f64;
extern "C" double global_5a0b70_79a6f8_f64;
extern "C" double global_5a0b70_a71040_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5a0b70(double);
extern "C" void __cdecl recover_5a0b70() { double value = pow(global_5a0b70_79a700_f64, global_5a0b70_79a6f8_f64); global_5a0b70_a71040_f64 = math_5a0b70(value + value); }
