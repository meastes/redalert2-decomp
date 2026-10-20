extern "C" double global_47dff0_79a700_f64;
extern "C" double global_47dff0_79a6f8_f64;
extern "C" double global_47dff0_850c98_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_47dff0(double);
extern "C" void __cdecl recover_47dff0() { double value = pow(global_47dff0_79a700_f64, global_47dff0_79a6f8_f64); global_47dff0_850c98_f64 = math_47dff0(value + value); }
