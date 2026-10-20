extern "C" double global_40fd20_79a700_f64;
extern "C" double global_40fd20_79a6f8_f64;
extern "C" double global_40fd20_839c90_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40fd20(double);
extern "C" void __cdecl recover_40fd20() { double value = pow(global_40fd20_79a700_f64, global_40fd20_79a6f8_f64); global_40fd20_839c90_f64 = math_40fd20(value + value); }
