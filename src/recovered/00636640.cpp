extern "C" double global_636640_79a700_f64;
extern "C" double global_636640_79a6f8_f64;
extern "C" double global_636640_ab6558_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_636640(double);
extern "C" void __cdecl recover_636640() { double value = pow(global_636640_79a700_f64, global_636640_79a6f8_f64); global_636640_ab6558_f64 = math_636640(value + value); }
