extern "C" double global_61c280_79a700_f64;
extern "C" double global_61c280_79a6f8_f64;
extern "C" double global_61c280_a767c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_61c280(double);
extern "C" void __cdecl recover_61c280() { double value = pow(global_61c280_79a700_f64, global_61c280_79a6f8_f64); global_61c280_a767c8_f64 = math_61c280(value + value); }
