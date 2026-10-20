extern "C" double global_70a430_79a700_f64;
extern "C" double global_70a430_79a6f8_f64;
extern "C" double global_70a430_ad05b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_70a430(double);
extern "C" void __cdecl recover_70a430() { double value = pow(global_70a430_79a700_f64, global_70a430_79a6f8_f64); global_70a430_ad05b0_f64 = math_70a430(value + value); }
