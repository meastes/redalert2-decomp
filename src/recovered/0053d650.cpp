extern "C" double global_53d650_79a700_f64;
extern "C" double global_53d650_79a6f8_f64;
extern "C" double global_53d650_a6eac0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_53d650(double);
extern "C" void __cdecl recover_53d650() { double value = pow(global_53d650_79a700_f64, global_53d650_79a6f8_f64); global_53d650_a6eac0_f64 = math_53d650(value + value); }
