extern "C" double global_532e80_79a700_f64;
extern "C" double global_532e80_79a6f8_f64;
extern "C" double global_532e80_a6e5e0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_532e80(double);
extern "C" void __cdecl recover_532e80() { double value = pow(global_532e80_79a700_f64, global_532e80_79a6f8_f64); global_532e80_a6e5e0_f64 = math_532e80(value + value); }
