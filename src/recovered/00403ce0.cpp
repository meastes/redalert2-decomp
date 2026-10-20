extern "C" double global_403ce0_79a700_f64;
extern "C" double global_403ce0_79a6f8_f64;
extern "C" double global_403ce0_830ec0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_403ce0(double);
extern "C" void __cdecl recover_403ce0() { double value = pow(global_403ce0_79a700_f64, global_403ce0_79a6f8_f64); global_403ce0_830ec0_f64 = math_403ce0(value + value); }
