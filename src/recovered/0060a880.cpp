extern "C" double global_60a880_79a700_f64;
extern "C" double global_60a880_79a6f8_f64;
extern "C" double global_60a880_a76548_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_60a880(double);
extern "C" void __cdecl recover_60a880() { double value = pow(global_60a880_79a700_f64, global_60a880_79a6f8_f64); global_60a880_a76548_f64 = math_60a880(value + value); }
