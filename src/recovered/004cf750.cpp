extern "C" double global_4cf750_79a700_f64;
extern "C" double global_4cf750_79a6f8_f64;
extern "C" double global_4cf750_866020_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4cf750(double);
extern "C" void __cdecl recover_4cf750() { double value = pow(global_4cf750_79a700_f64, global_4cf750_79a6f8_f64); global_4cf750_866020_f64 = math_4cf750(value + value); }
