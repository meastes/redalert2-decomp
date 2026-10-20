extern "C" double global_605f30_79a700_f64;
extern "C" double global_605f30_79a6f8_f64;
extern "C" double global_605f30_a76450_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_605f30(double);
extern "C" void __cdecl recover_605f30() { double value = pow(global_605f30_79a700_f64, global_605f30_79a6f8_f64); global_605f30_a76450_f64 = math_605f30(value + value); }
