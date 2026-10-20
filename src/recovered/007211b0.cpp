extern "C" double global_7211b0_79a700_f64;
extern "C" double global_7211b0_79a6f8_f64;
extern "C" double global_7211b0_af9128_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_7211b0(double);
extern "C" void __cdecl recover_7211b0() { double value = pow(global_7211b0_79a700_f64, global_7211b0_79a6f8_f64); global_7211b0_af9128_f64 = math_7211b0(value + value); }
