extern "C" double global_6d9950_79a700_f64;
extern "C" double global_6d9950_79a6f8_f64;
extern "C" double global_6d9950_ac01f0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6d9950(double);
extern "C" void __cdecl recover_6d9950() { double value = pow(global_6d9950_79a700_f64, global_6d9950_79a6f8_f64); global_6d9950_ac01f0_f64 = math_6d9950(value + value); }
