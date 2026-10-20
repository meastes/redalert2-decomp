extern "C" double global_4dd600_79a700_f64;
extern "C" double global_4dd600_79a6f8_f64;
extern "C" double global_4dd600_a40da8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4dd600(double);
extern "C" void __cdecl recover_4dd600() { double value = pow(global_4dd600_79a700_f64, global_4dd600_79a6f8_f64); global_4dd600_a40da8_f64 = math_4dd600(value + value); }
