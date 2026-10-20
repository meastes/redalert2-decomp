extern "C" double global_4e0700_79a700_f64;
extern "C" double global_4e0700_79a6f8_f64;
extern "C" double global_4e0700_a40e98_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4e0700(double);
extern "C" void __cdecl recover_4e0700() { double value = pow(global_4e0700_79a700_f64, global_4e0700_79a6f8_f64); global_4e0700_a40e98_f64 = math_4e0700(value + value); }
