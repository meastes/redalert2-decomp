extern "C" double global_539170_79a700_f64;
extern "C" double global_539170_79a6f8_f64;
extern "C" double global_539170_a6e930_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_539170(double);
extern "C" void __cdecl recover_539170() { double value = pow(global_539170_79a700_f64, global_539170_79a6f8_f64); global_539170_a6e930_f64 = math_539170(value + value); }
