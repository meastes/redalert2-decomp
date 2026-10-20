extern "C" double global_4d0d10_79a700_f64;
extern "C" double global_4d0d10_79a6f8_f64;
extern "C" double global_4d0d10_8660a8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4d0d10(double);
extern "C" void __cdecl recover_4d0d10() { double value = pow(global_4d0d10_79a700_f64, global_4d0d10_79a6f8_f64); global_4d0d10_8660a8_f64 = math_4d0d10(value + value); }
