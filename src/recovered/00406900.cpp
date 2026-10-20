extern "C" double global_406900_79a700_f64;
extern "C" double global_406900_79a6f8_f64;
extern "C" double global_406900_831160_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_406900(double);
extern "C" void __cdecl recover_406900() { double value = pow(global_406900_79a700_f64, global_406900_79a6f8_f64); global_406900_831160_f64 = math_406900(value + value); }
