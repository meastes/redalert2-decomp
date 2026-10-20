extern "C" double global_637030_79a700_f64;
extern "C" double global_637030_79a6f8_f64;
extern "C" double global_637030_ab65d0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_637030(double);
extern "C" void __cdecl recover_637030() { double value = pow(global_637030_79a700_f64, global_637030_79a6f8_f64); global_637030_ab65d0_f64 = math_637030(value + value); }
