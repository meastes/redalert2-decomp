extern "C" double global_5239a0_79a700_f64;
extern "C" double global_5239a0_79a6f8_f64;
extern "C" double global_5239a0_a52390_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5239a0(double);
extern "C" void __cdecl recover_5239a0() { double value = pow(global_5239a0_79a700_f64, global_5239a0_79a6f8_f64); global_5239a0_a52390_f64 = math_5239a0(value + value); }
