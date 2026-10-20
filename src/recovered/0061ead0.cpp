extern "C" double global_61ead0_79a700_f64;
extern "C" double global_61ead0_79a6f8_f64;
extern "C" double global_61ead0_a769c0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_61ead0(double);
extern "C" void __cdecl recover_61ead0() { double value = pow(global_61ead0_79a700_f64, global_61ead0_79a6f8_f64); global_61ead0_a769c0_f64 = math_61ead0(value + value); }
