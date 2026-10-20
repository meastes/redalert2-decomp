extern "C" double global_4831c0_79a700_f64;
extern "C" double global_4831c0_79a6f8_f64;
extern "C" double global_4831c0_850e38_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4831c0(double);
extern "C" void __cdecl recover_4831c0() { double value = pow(global_4831c0_79a700_f64, global_4831c0_79a6f8_f64); global_4831c0_850e38_f64 = math_4831c0(value + value); }
