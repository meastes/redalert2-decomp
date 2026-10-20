extern "C" double global_5d5560_79a700_f64;
extern "C" double global_5d5560_79a6f8_f64;
extern "C" double global_5d5560_a72f68_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5d5560(double);
extern "C" void __cdecl recover_5d5560() { double value = pow(global_5d5560_79a700_f64, global_5d5560_79a6f8_f64); global_5d5560_a72f68_f64 = math_5d5560(value + value); }
