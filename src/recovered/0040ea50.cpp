extern "C" double global_40ea50_79a700_f64;
extern "C" double global_40ea50_79a6f8_f64;
extern "C" double global_40ea50_8399f0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40ea50(double);
extern "C" void __cdecl recover_40ea50() { double value = pow(global_40ea50_79a700_f64, global_40ea50_79a6f8_f64); global_40ea50_8399f0_f64 = math_40ea50(value + value); }
