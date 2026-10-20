extern "C" double global_5aa550_79a700_f64;
extern "C" double global_5aa550_79a6f8_f64;
extern "C" double global_5aa550_a71598_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5aa550(double);
extern "C" void __cdecl recover_5aa550() { double value = pow(global_5aa550_79a700_f64, global_5aa550_79a6f8_f64); global_5aa550_a71598_f64 = math_5aa550(value + value); }
