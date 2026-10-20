extern "C" double global_76be60_79a700_f64;
extern "C" double global_76be60_79a6f8_f64;
extern "C" double global_76be60_b2aec8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_76be60(double);
extern "C" void __cdecl recover_76be60() { double value = pow(global_76be60_79a700_f64, global_76be60_79a6f8_f64); global_76be60_b2aec8_f64 = math_76be60(value + value); }
