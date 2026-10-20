extern "C" double global_470490_79a700_f64;
extern "C" double global_470490_79a6f8_f64;
extern "C" double global_470490_850be0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_470490(double);
extern "C" void __cdecl recover_470490() { double value = pow(global_470490_79a700_f64, global_470490_79a6f8_f64); global_470490_850be0_f64 = math_470490(value + value); }
