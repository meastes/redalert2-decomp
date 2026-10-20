extern "C" double global_42bcf0_79a700_f64;
extern "C" double global_42bcf0_79a6f8_f64;
extern "C" double global_42bcf0_84e840_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_42bcf0(double);
extern "C" void __cdecl recover_42bcf0() { double value = pow(global_42bcf0_79a700_f64, global_42bcf0_79a6f8_f64); global_42bcf0_84e840_f64 = math_42bcf0(value + value); }
