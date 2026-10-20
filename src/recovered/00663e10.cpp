extern "C" double global_663e10_79a700_f64;
extern "C" double global_663e10_79a6f8_f64;
extern "C" double global_663e10_ab6f38_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_663e10(double);
extern "C" void __cdecl recover_663e10() { double value = pow(global_663e10_79a700_f64, global_663e10_79a6f8_f64); global_663e10_ab6f38_f64 = math_663e10(value + value); }
