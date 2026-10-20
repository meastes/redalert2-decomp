extern "C" double global_6a0290_79a700_f64;
extern "C" double global_6a0290_79a6f8_f64;
extern "C" double global_6a0290_abe2a0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6a0290(double);
extern "C" void __cdecl recover_6a0290() { double value = pow(global_6a0290_79a700_f64, global_6a0290_79a6f8_f64); global_6a0290_abe2a0_f64 = math_6a0290(value + value); }
