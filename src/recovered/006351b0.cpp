extern "C" double global_6351b0_79a700_f64;
extern "C" double global_6351b0_79a6f8_f64;
extern "C" double global_6351b0_ab64c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6351b0(double);
extern "C" void __cdecl recover_6351b0() { double value = pow(global_6351b0_79a700_f64, global_6351b0_79a6f8_f64); global_6351b0_ab64c8_f64 = math_6351b0(value + value); }
