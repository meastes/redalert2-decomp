extern "C" double global_437740_79a700_f64;
extern "C" double global_437740_79a6f8_f64;
extern "C" double global_437740_84ec90_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_437740(double);
extern "C" void __cdecl recover_437740() { double value = pow(global_437740_79a700_f64, global_437740_79a6f8_f64); global_437740_84ec90_f64 = math_437740(value + value); }
