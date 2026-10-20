extern "C" double global_426930_79a700_f64;
extern "C" double global_426930_79a6f8_f64;
extern "C" double global_426930_84c7b8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_426930(double);
extern "C" void __cdecl recover_426930() { double value = pow(global_426930_79a700_f64, global_426930_79a6f8_f64); global_426930_84c7b8_f64 = math_426930(value + value); }
