extern "C" double global_72d390_79a700_f64;
extern "C" double global_72d390_79a6f8_f64;
extern "C" double global_72d390_b25968_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_72d390(double);
extern "C" void __cdecl recover_72d390() { double value = pow(global_72d390_79a700_f64, global_72d390_79a6f8_f64); global_72d390_b25968_f64 = math_72d390(value + value); }
