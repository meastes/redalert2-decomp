extern "C" double global_67ac40_79a700_f64;
extern "C" double global_67ac40_79a6f8_f64;
extern "C" double global_67ac40_ab9218_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_67ac40(double);
extern "C" void __cdecl recover_67ac40() { double value = pow(global_67ac40_79a700_f64, global_67ac40_79a6f8_f64); global_67ac40_ab9218_f64 = math_67ac40(value + value); }
