extern "C" double global_53f290_79a700_f64;
extern "C" double global_53f290_79a6f8_f64;
extern "C" double global_53f290_a6eb58_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_53f290(double);
extern "C" void __cdecl recover_53f290() { double value = pow(global_53f290_79a700_f64, global_53f290_79a6f8_f64); global_53f290_a6eb58_f64 = math_53f290(value + value); }
