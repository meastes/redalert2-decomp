extern "C" double global_468770_79a700_f64;
extern "C" double global_468770_79a6f8_f64;
extern "C" double global_468770_850648_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_468770(double);
extern "C" void __cdecl recover_468770() { double value = pow(global_468770_79a700_f64, global_468770_79a6f8_f64); global_468770_850648_f64 = math_468770(value + value); }
