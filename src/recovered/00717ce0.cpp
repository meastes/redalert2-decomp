extern "C" double global_717ce0_79a700_f64;
extern "C" double global_717ce0_79a6f8_f64;
extern "C" double global_717ce0_af7388_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_717ce0(double);
extern "C" void __cdecl recover_717ce0() { double value = pow(global_717ce0_79a700_f64, global_717ce0_79a6f8_f64); global_717ce0_af7388_f64 = math_717ce0(value + value); }
