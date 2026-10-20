extern "C" double global_4f8f20_79a700_f64;
extern "C" double global_4f8f20_79a6f8_f64;
extern "C" double global_4f8f20_a40ff0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4f8f20(double);
extern "C" void __cdecl recover_4f8f20() { double value = pow(global_4f8f20_79a700_f64, global_4f8f20_79a6f8_f64); global_4f8f20_a40ff0_f64 = math_4f8f20(value + value); }
