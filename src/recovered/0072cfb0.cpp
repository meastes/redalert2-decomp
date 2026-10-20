extern "C" double global_72cfb0_79a700_f64;
extern "C" double global_72cfb0_79a6f8_f64;
extern "C" double global_72cfb0_b258f0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_72cfb0(double);
extern "C" void __cdecl recover_72cfb0() { double value = pow(global_72cfb0_79a700_f64, global_72cfb0_79a6f8_f64); global_72cfb0_b258f0_f64 = math_72cfb0(value + value); }
