extern "C" double global_5dc3d0_79a700_f64;
extern "C" double global_5dc3d0_79a6f8_f64;
extern "C" double global_5dc3d0_a73158_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_5dc3d0(double);
extern "C" void __cdecl recover_5dc3d0() { double value = pow(global_5dc3d0_79a700_f64, global_5dc3d0_79a6f8_f64); global_5dc3d0_a73158_f64 = math_5dc3d0(value + value); }
