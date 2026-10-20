extern "C" double global_682620_79a700_f64;
extern "C" double global_682620_79a6f8_f64;
extern "C" double global_682620_abcda8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_682620(double);
extern "C" void __cdecl recover_682620() { double value = pow(global_682620_79a700_f64, global_682620_79a6f8_f64); global_682620_abcda8_f64 = math_682620(value + value); }
