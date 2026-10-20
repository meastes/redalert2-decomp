extern "C" double global_51ef10_79a700_f64;
extern "C" double global_51ef10_79a6f8_f64;
extern "C" double global_51ef10_a518b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_51ef10(double);
extern "C" void __cdecl recover_51ef10() { double value = pow(global_51ef10_79a700_f64, global_51ef10_79a6f8_f64); global_51ef10_a518b0_f64 = math_51ef10(value + value); }
