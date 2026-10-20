extern "C" double global_4694c0_79a700_f64;
extern "C" double global_4694c0_79a6f8_f64;
extern "C" double global_4694c0_850748_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4694c0(double);
extern "C" void __cdecl recover_4694c0() { double value = pow(global_4694c0_79a700_f64, global_4694c0_79a6f8_f64); global_4694c0_850748_f64 = math_4694c0(value + value); }
