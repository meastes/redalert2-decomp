extern "C" double global_73a110_79a700_f64;
extern "C" double global_73a110_79a6f8_f64;
extern "C" double global_73a110_b26498_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_73a110(double);
extern "C" void __cdecl recover_73a110() { double value = pow(global_73a110_79a700_f64, global_73a110_79a6f8_f64); global_73a110_b26498_f64 = math_73a110(value + value); }
