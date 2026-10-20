extern "C" double global_535740_79a700_f64;
extern "C" double global_535740_79a6f8_f64;
extern "C" double global_535740_a6e770_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_535740(double);
extern "C" void __cdecl recover_535740() { double value = pow(global_535740_79a700_f64, global_535740_79a6f8_f64); global_535740_a6e770_f64 = math_535740(value + value); }
