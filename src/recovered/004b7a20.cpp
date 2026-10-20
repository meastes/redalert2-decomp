extern "C" double global_4b7a20_79a700_f64;
extern "C" double global_4b7a20_79a6f8_f64;
extern "C" double global_4b7a20_865bc0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4b7a20(double);
extern "C" void __cdecl recover_4b7a20() { double value = pow(global_4b7a20_79a700_f64, global_4b7a20_79a6f8_f64); global_4b7a20_865bc0_f64 = math_4b7a20(value + value); }
