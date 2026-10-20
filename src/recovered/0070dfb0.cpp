extern "C" double global_70dfb0_79a700_f64;
extern "C" double global_70dfb0_79a6f8_f64;
extern "C" double global_70dfb0_ad06b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_70dfb0(double);
extern "C" void __cdecl recover_70dfb0() { double value = pow(global_70dfb0_79a700_f64, global_70dfb0_79a6f8_f64); global_70dfb0_ad06b0_f64 = math_70dfb0(value + value); }
