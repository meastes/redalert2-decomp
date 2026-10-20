extern "C" double global_45f120_79a700_f64;
extern "C" double global_45f120_79a6f8_f64;
extern "C" double global_45f120_8502e0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_45f120(double);
extern "C" void __cdecl recover_45f120() { double value = pow(global_45f120_79a700_f64, global_45f120_79a6f8_f64); global_45f120_8502e0_f64 = math_45f120(value + value); }
