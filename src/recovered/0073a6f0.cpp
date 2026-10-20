extern "C" double global_73a6f0_79a700_f64;
extern "C" double global_73a6f0_79a6f8_f64;
extern "C" double global_73a6f0_b28dd8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_73a6f0(double);
extern "C" void __cdecl recover_73a6f0() { double value = pow(global_73a6f0_79a700_f64, global_73a6f0_79a6f8_f64); global_73a6f0_b28dd8_f64 = math_73a6f0(value + value); }
