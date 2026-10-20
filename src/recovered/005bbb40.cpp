extern "C" double global_5bbb40_79a700_f64;
extern "C" double global_5bbb40_79a6f8_f64;
extern "C" double global_5bbb40_a71e08_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5bbb40(double);
extern "C" void __cdecl recover_5bbb40() { double value = pow(global_5bbb40_79a700_f64, global_5bbb40_79a6f8_f64); global_5bbb40_a71e08_f64 = math_5bbb40(value + value); }
