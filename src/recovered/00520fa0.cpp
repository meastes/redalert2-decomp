extern "C" double global_520fa0_79a700_f64;
extern "C" double global_520fa0_79a6f8_f64;
extern "C" double global_520fa0_a51e00_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_520fa0(double);
extern "C" void __cdecl recover_520fa0() { double value = pow(global_520fa0_79a700_f64, global_520fa0_79a6f8_f64); global_520fa0_a51e00_f64 = math_520fa0(value + value); }
