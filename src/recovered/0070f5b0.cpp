extern "C" double global_70f5b0_79a700_f64;
extern "C" double global_70f5b0_79a6f8_f64;
extern "C" double global_70f5b0_ad0730_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_70f5b0(double);
extern "C" void __cdecl recover_70f5b0() { double value = pow(global_70f5b0_79a700_f64, global_70f5b0_79a6f8_f64); global_70f5b0_ad0730_f64 = math_70f5b0(value + value); }
