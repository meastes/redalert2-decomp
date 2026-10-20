extern "C" double global_622fb0_79a700_f64;
extern "C" double global_622fb0_79a6f8_f64;
extern "C" double global_622fb0_a780c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_622fb0(double);
extern "C" void __cdecl recover_622fb0() { double value = pow(global_622fb0_79a700_f64, global_622fb0_79a6f8_f64); global_622fb0_a780c8_f64 = math_622fb0(value + value); }
