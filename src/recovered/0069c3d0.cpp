extern "C" double global_69c3d0_79a700_f64;
extern "C" double global_69c3d0_79a6f8_f64;
extern "C" double global_69c3d0_abd770_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_69c3d0(double);
extern "C" void __cdecl recover_69c3d0() { double value = pow(global_69c3d0_79a700_f64, global_69c3d0_79a6f8_f64); global_69c3d0_abd770_f64 = math_69c3d0(value + value); }
