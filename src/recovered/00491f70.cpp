extern "C" double global_491f70_79a700_f64;
extern "C" double global_491f70_79a6f8_f64;
extern "C" double global_491f70_851b60_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_491f70(double);
extern "C" void __cdecl recover_491f70() { double value = pow(global_491f70_79a700_f64, global_491f70_79a6f8_f64); global_491f70_851b60_f64 = math_491f70(value + value); }
