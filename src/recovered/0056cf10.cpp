extern "C" double global_56cf10_79a700_f64;
extern "C" double global_56cf10_79a6f8_f64;
extern "C" double global_56cf10_a6fc58_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_56cf10(double);
extern "C" void __cdecl recover_56cf10() { double value = pow(global_56cf10_79a700_f64, global_56cf10_79a6f8_f64); global_56cf10_a6fc58_f64 = math_56cf10(value + value); }
