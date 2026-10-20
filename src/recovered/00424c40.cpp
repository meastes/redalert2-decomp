extern "C" double global_424c40_79a700_f64;
extern "C" double global_424c40_79a6f8_f64;
extern "C" double global_424c40_84c740_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_424c40(double);
extern "C" void __cdecl recover_424c40() { double value = pow(global_424c40_79a700_f64, global_424c40_79a6f8_f64); global_424c40_84c740_f64 = math_424c40(value + value); }
