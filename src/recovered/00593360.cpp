extern "C" double global_593360_79a700_f64;
extern "C" double global_593360_79a6f8_f64;
extern "C" double global_593360_a70b78_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_593360(double);
extern "C" void __cdecl recover_593360() { double value = pow(global_593360_79a700_f64, global_593360_79a6f8_f64); global_593360_a70b78_f64 = math_593360(value + value); }
