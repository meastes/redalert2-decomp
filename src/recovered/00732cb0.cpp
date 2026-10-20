extern "C" double global_732cb0_79a700_f64;
extern "C" double global_732cb0_79a6f8_f64;
extern "C" double global_732cb0_b25b48_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_732cb0(double);
extern "C" void __cdecl recover_732cb0() { double value = pow(global_732cb0_79a700_f64, global_732cb0_79a6f8_f64); global_732cb0_b25b48_f64 = math_732cb0(value + value); }
