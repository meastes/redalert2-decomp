extern "C" double global_620f50_79a700_f64;
extern "C" double global_620f50_79a6f8_f64;
extern "C" double global_620f50_a76b18_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_620f50(double);
extern "C" void __cdecl recover_620f50() { double value = pow(global_620f50_79a700_f64, global_620f50_79a6f8_f64); global_620f50_a76b18_f64 = math_620f50(value + value); }
