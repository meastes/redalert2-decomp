extern "C" double global_40dc70_79a700_f64;
extern "C" double global_40dc70_79a6f8_f64;
extern "C" double global_40dc70_8396d8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40dc70(double);
extern "C" void __cdecl recover_40dc70() { double value = pow(global_40dc70_79a700_f64, global_40dc70_79a6f8_f64); global_40dc70_8396d8_f64 = math_40dc70(value + value); }
