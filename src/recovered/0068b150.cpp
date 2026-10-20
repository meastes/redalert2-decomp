extern "C" double global_68b150_79a700_f64;
extern "C" double global_68b150_79a6f8_f64;
extern "C" double global_68b150_abd068_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_68b150(double);
extern "C" void __cdecl recover_68b150() { double value = pow(global_68b150_79a700_f64, global_68b150_79a6f8_f64); global_68b150_abd068_f64 = math_68b150(value + value); }
