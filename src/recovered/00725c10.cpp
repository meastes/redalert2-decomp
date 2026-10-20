extern "C" double global_725c10_79a700_f64;
extern "C" double global_725c10_79a6f8_f64;
extern "C" double global_725c10_b25608_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_725c10(double);
extern "C" void __cdecl recover_725c10() { double value = pow(global_725c10_79a700_f64, global_725c10_79a6f8_f64); global_725c10_b25608_f64 = math_725c10(value + value); }
