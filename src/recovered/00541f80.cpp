extern "C" double global_541f80_79a700_f64;
extern "C" double global_541f80_79a6f8_f64;
extern "C" double global_541f80_a6ec08_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_541f80(double);
extern "C" void __cdecl recover_541f80() { double value = pow(global_541f80_79a700_f64, global_541f80_79a6f8_f64); global_541f80_a6ec08_f64 = math_541f80(value + value); }
