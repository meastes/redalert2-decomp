extern "C" double global_76aab0_79a700_f64;
extern "C" double global_76aab0_79a6f8_f64;
extern "C" double global_76aab0_b2ae48_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_76aab0(double);
extern "C" void __cdecl recover_76aab0() { double value = pow(global_76aab0_79a700_f64, global_76aab0_79a6f8_f64); global_76aab0_b2ae48_f64 = math_76aab0(value + value); }
