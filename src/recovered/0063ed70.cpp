extern "C" double global_63ed70_79a700_f64;
extern "C" double global_63ed70_79a6f8_f64;
extern "C" double global_63ed70_ab6ce8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_63ed70(double);
extern "C" void __cdecl recover_63ed70() { double value = pow(global_63ed70_79a700_f64, global_63ed70_79a6f8_f64); global_63ed70_ab6ce8_f64 = math_63ed70(value + value); }
