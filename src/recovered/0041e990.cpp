extern "C" double global_41e990_79a700_f64;
extern "C" double global_41e990_79a6f8_f64;
extern "C" double global_41e990_83c618_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_41e990(double);
extern "C" void __cdecl recover_41e990() { double value = pow(global_41e990_79a700_f64, global_41e990_79a6f8_f64); global_41e990_83c618_f64 = math_41e990(value + value); }
