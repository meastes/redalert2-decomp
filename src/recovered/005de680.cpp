extern "C" double global_5de680_79a700_f64;
extern "C" double global_5de680_79a6f8_f64;
extern "C" double global_5de680_a73680_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5de680(double);
extern "C" void __cdecl recover_5de680() { double value = pow(global_5de680_79a700_f64, global_5de680_79a6f8_f64); global_5de680_a73680_f64 = math_5de680(value + value); }
