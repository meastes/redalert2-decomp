extern "C" double global_698ae0_79a700_f64;
extern "C" double global_698ae0_79a6f8_f64;
extern "C" double global_698ae0_abd4c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_698ae0(double);
extern "C" void __cdecl recover_698ae0() { double value = pow(global_698ae0_79a700_f64, global_698ae0_79a6f8_f64); global_698ae0_abd4c8_f64 = math_698ae0(value + value); }
