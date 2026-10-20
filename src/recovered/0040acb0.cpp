extern "C" double global_40acb0_79a700_f64;
extern "C" double global_40acb0_79a6f8_f64;
extern "C" double global_40acb0_832260_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40acb0(double);
extern "C" void __cdecl recover_40acb0() { double value = pow(global_40acb0_79a700_f64, global_40acb0_79a6f8_f64); global_40acb0_832260_f64 = math_40acb0(value + value); }
