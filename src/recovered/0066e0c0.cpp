extern "C" double global_66e0c0_79a700_f64;
extern "C" double global_66e0c0_79a6f8_f64;
extern "C" double global_66e0c0_ab71e0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_66e0c0(double);
extern "C" void __cdecl recover_66e0c0() { double value = pow(global_66e0c0_79a700_f64, global_66e0c0_79a6f8_f64); global_66e0c0_ab71e0_f64 = math_66e0c0(value + value); }
