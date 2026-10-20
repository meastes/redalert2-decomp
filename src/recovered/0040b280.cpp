extern "C" double global_40b280_79a700_f64;
extern "C" double global_40b280_79a6f8_f64;
extern "C" double global_40b280_8322c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40b280(double);
extern "C" void __cdecl recover_40b280() { double value = pow(global_40b280_79a700_f64, global_40b280_79a6f8_f64); global_40b280_8322c8_f64 = math_40b280(value + value); }
