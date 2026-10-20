extern "C" double global_51ecf0_79a700_f64;
extern "C" double global_51ecf0_79a6f8_f64;
extern "C" double global_51ecf0_a51810_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_51ecf0(double);
extern "C" void __cdecl recover_51ecf0() { double value = pow(global_51ecf0_79a700_f64, global_51ecf0_79a6f8_f64); global_51ecf0_a51810_f64 = math_51ecf0(value + value); }
