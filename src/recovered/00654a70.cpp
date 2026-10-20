extern "C" double global_654a70_79a700_f64;
extern "C" double global_654a70_79a6f8_f64;
extern "C" double global_654a70_ab6e18_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_654a70(double);
extern "C" void __cdecl recover_654a70() { double value = pow(global_654a70_79a700_f64, global_654a70_79a6f8_f64); global_654a70_ab6e18_f64 = math_654a70(value + value); }
