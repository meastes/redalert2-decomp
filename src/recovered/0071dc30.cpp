extern "C" double global_71dc30_79a700_f64;
extern "C" double global_71dc30_79a6f8_f64;
extern "C" double global_71dc30_af9048_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_71dc30(double);
extern "C" void __cdecl recover_71dc30() { double value = pow(global_71dc30_79a700_f64, global_71dc30_79a6f8_f64); global_71dc30_af9048_f64 = math_71dc30(value + value); }
