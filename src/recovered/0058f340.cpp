extern "C" double global_58f340_79a700_f64;
extern "C" double global_58f340_79a6f8_f64;
extern "C" double global_58f340_a70a88_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_58f340(double);
extern "C" void __cdecl recover_58f340() { double value = pow(global_58f340_79a700_f64, global_58f340_79a6f8_f64); global_58f340_a70a88_f64 = math_58f340(value + value); }
