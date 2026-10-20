extern "C" double global_620430_79a700_f64;
extern "C" double global_620430_79a6f8_f64;
extern "C" double global_620430_a76ab0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_620430(double);
extern "C" void __cdecl recover_620430() { double value = pow(global_620430_79a700_f64, global_620430_79a6f8_f64); global_620430_a76ab0_f64 = math_620430(value + value); }
