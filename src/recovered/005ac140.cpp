extern "C" double global_5ac140_79a700_f64;
extern "C" double global_5ac140_79a6f8_f64;
extern "C" double global_5ac140_a717a8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5ac140(double);
extern "C" void __cdecl recover_5ac140() { double value = pow(global_5ac140_79a700_f64, global_5ac140_79a6f8_f64); global_5ac140_a717a8_f64 = math_5ac140(value + value); }
