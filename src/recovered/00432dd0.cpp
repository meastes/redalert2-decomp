extern "C" double global_432dd0_79a700_f64;
extern "C" double global_432dd0_79a6f8_f64;
extern "C" double global_432dd0_84ea10_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_432dd0(double);
extern "C" void __cdecl recover_432dd0() { double value = pow(global_432dd0_79a700_f64, global_432dd0_79a6f8_f64); global_432dd0_84ea10_f64 = math_432dd0(value + value); }
