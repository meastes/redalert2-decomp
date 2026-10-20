extern "C" double global_481670_79a700_f64;
extern "C" double global_481670_79a6f8_f64;
extern "C" double global_481670_850db8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_481670(double);
extern "C" void __cdecl recover_481670() { double value = pow(global_481670_79a700_f64, global_481670_79a6f8_f64); global_481670_850db8_f64 = math_481670(value + value); }
