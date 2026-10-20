extern "C" double global_46ddf0_79a700_f64;
extern "C" double global_46ddf0_79a6f8_f64;
extern "C" double global_46ddf0_8507c0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_46ddf0(double);
extern "C" void __cdecl recover_46ddf0() { double value = pow(global_46ddf0_79a700_f64, global_46ddf0_79a6f8_f64); global_46ddf0_8507c0_f64 = math_46ddf0(value + value); }
