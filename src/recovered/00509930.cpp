extern "C" double global_509930_79a700_f64;
extern "C" double global_509930_79a6f8_f64;
extern "C" double global_509930_a41158_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_509930(double);
extern "C" void __cdecl recover_509930() { double value = pow(global_509930_79a700_f64, global_509930_79a6f8_f64); global_509930_a41158_f64 = math_509930(value + value); }
