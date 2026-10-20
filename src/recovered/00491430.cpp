extern "C" double global_491430_79a700_f64;
extern "C" double global_491430_79a6f8_f64;
extern "C" double global_491430_851aa8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_491430(double);
extern "C" void __cdecl recover_491430() { double value = pow(global_491430_79a700_f64, global_491430_79a6f8_f64); global_491430_851aa8_f64 = math_491430(value + value); }
