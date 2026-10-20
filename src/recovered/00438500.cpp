extern "C" double global_438500_79a700_f64;
extern "C" double global_438500_79a6f8_f64;
extern "C" double global_438500_84ed18_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_438500(double);
extern "C" void __cdecl recover_438500() { double value = pow(global_438500_79a700_f64, global_438500_79a6f8_f64); global_438500_84ed18_f64 = math_438500(value + value); }
