extern "C" double global_65b2c0_79a700_f64;
extern "C" double global_65b2c0_79a6f8_f64;
extern "C" double global_65b2c0_ab6e90_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_65b2c0(double);
extern "C" void __cdecl recover_65b2c0() { double value = pow(global_65b2c0_79a700_f64, global_65b2c0_79a6f8_f64); global_65b2c0_ab6e90_f64 = math_65b2c0(value + value); }
