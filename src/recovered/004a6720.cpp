extern "C" double global_4a6720_79a700_f64;
extern "C" double global_4a6720_79a6f8_f64;
extern "C" double global_4a6720_852aa0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4a6720(double);
extern "C" void __cdecl recover_4a6720() { double value = pow(global_4a6720_79a700_f64, global_4a6720_79a6f8_f64); global_4a6720_852aa0_f64 = math_4a6720(value + value); }
