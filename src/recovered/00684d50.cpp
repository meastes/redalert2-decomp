extern "C" double global_684d50_79a700_f64;
extern "C" double global_684d50_79a6f8_f64;
extern "C" double global_684d50_abce48_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_684d50(double);
extern "C" void __cdecl recover_684d50() { double value = pow(global_684d50_79a700_f64, global_684d50_79a6f8_f64); global_684d50_abce48_f64 = math_684d50(value + value); }
