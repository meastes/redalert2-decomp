extern "C" double global_5dd320_79a700_f64;
extern "C" double global_5dd320_79a6f8_f64;
extern "C" double global_5dd320_a73320_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5dd320(double);
extern "C" void __cdecl recover_5dd320() { double value = pow(global_5dd320_79a700_f64, global_5dd320_79a6f8_f64); global_5dd320_a73320_f64 = math_5dd320(value + value); }
