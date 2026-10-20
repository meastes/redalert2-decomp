extern "C" double global_639790_79a700_f64;
extern "C" double global_639790_79a6f8_f64;
extern "C" double global_639790_ab6690_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_639790(double);
extern "C" void __cdecl recover_639790() { double value = pow(global_639790_79a700_f64, global_639790_79a6f8_f64); global_639790_ab6690_f64 = math_639790(value + value); }
