extern "C" double global_61d260_79a700_f64;
extern "C" double global_61d260_79a6f8_f64;
extern "C" double global_61d260_a76948_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_61d260(double);
extern "C" void __cdecl recover_61d260() { double value = pow(global_61d260_79a700_f64, global_61d260_79a6f8_f64); global_61d260_a76948_f64 = math_61d260(value + value); }
