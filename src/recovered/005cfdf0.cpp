extern "C" double global_5cfdf0_79a700_f64;
extern "C" double global_5cfdf0_79a6f8_f64;
extern "C" double global_5cfdf0_a72e68_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5cfdf0(double);
extern "C" void __cdecl recover_5cfdf0() { double value = pow(global_5cfdf0_79a700_f64, global_5cfdf0_79a6f8_f64); global_5cfdf0_a72e68_f64 = math_5cfdf0(value + value); }
