extern "C" double global_71fef0_79a700_f64;
extern "C" double global_71fef0_79a6f8_f64;
extern "C" double global_71fef0_af90b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_71fef0(double);
extern "C" void __cdecl recover_71fef0() { double value = pow(global_71fef0_79a700_f64, global_71fef0_79a6f8_f64); global_71fef0_af90b0_f64 = math_71fef0(value + value); }
