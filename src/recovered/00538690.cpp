extern "C" double global_538690_79a700_f64;
extern "C" double global_538690_79a6f8_f64;
extern "C" double global_538690_a6e8b8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_538690(double);
extern "C" void __cdecl recover_538690() { double value = pow(global_538690_79a700_f64, global_538690_79a6f8_f64); global_538690_a6e8b8_f64 = math_538690(value + value); }
