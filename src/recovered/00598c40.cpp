extern "C" double global_598c40_79a700_f64;
extern "C" double global_598c40_79a6f8_f64;
extern "C" double global_598c40_a70d90_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_598c40(double);
extern "C" void __cdecl recover_598c40() { double value = pow(global_598c40_79a700_f64, global_598c40_79a6f8_f64); global_598c40_a70d90_f64 = math_598c40(value + value); }
