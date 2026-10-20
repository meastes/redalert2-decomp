extern "C" double global_715480_79a700_f64;
extern "C" double global_715480_79a6f8_f64;
extern "C" double global_715480_ad0888_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_715480(double);
extern "C" void __cdecl recover_715480() { double value = pow(global_715480_79a700_f64, global_715480_79a6f8_f64); global_715480_ad0888_f64 = math_715480(value + value); }
