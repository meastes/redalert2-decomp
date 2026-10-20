extern "C" double global_4b4690_79a700_f64;
extern "C" double global_4b4690_79a6f8_f64;
extern "C" double global_4b4690_855958_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4b4690(double);
extern "C" void __cdecl recover_4b4690() { double value = pow(global_4b4690_79a700_f64, global_4b4690_79a6f8_f64); global_4b4690_855958_f64 = math_4b4690(value + value); }
