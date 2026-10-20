extern "C" double global_465a00_79a700_f64;
extern "C" double global_465a00_79a6f8_f64;
extern "C" double global_465a00_850470_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_465a00(double);
extern "C" void __cdecl recover_465a00() { double value = pow(global_465a00_79a700_f64, global_465a00_79a6f8_f64); global_465a00_850470_f64 = math_465a00(value + value); }
