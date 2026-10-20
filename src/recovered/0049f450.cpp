extern "C" double global_49f450_79a700_f64;
extern "C" double global_49f450_79a6f8_f64;
extern "C" double global_49f450_852980_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_49f450(double);
extern "C" void __cdecl recover_49f450() { double value = pow(global_49f450_79a700_f64, global_49f450_79a6f8_f64); global_49f450_852980_f64 = math_49f450(value + value); }
