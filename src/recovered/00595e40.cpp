extern "C" double global_595e40_79a700_f64;
extern "C" double global_595e40_79a6f8_f64;
extern "C" double global_595e40_a70d18_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_595e40(double);
extern "C" void __cdecl recover_595e40() { double value = pow(global_595e40_79a700_f64, global_595e40_79a6f8_f64); global_595e40_a70d18_f64 = math_595e40(value + value); }
