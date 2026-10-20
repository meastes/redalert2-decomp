extern "C" double global_72bbd0_79a700_f64;
extern "C" double global_72bbd0_79a6f8_f64;
extern "C" double global_72bbd0_b25878_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_72bbd0(double);
extern "C" void __cdecl recover_72bbd0() { double value = pow(global_72bbd0_79a700_f64, global_72bbd0_79a6f8_f64); global_72bbd0_b25878_f64 = math_72bbd0(value + value); }
