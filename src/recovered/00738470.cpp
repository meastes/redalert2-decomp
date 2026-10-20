extern "C" double global_738470_79a700_f64;
extern "C" double global_738470_79a6f8_f64;
extern "C" double global_738470_b26420_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_738470(double);
extern "C" void __cdecl recover_738470() { double value = pow(global_738470_79a700_f64, global_738470_79a6f8_f64); global_738470_b26420_f64 = math_738470(value + value); }
