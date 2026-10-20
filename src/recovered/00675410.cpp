extern "C" double global_675410_79a700_f64;
extern "C" double global_675410_79a6f8_f64;
extern "C" double global_675410_ab91b0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_675410(double);
extern "C" void __cdecl recover_675410() { double value = pow(global_675410_79a700_f64, global_675410_79a6f8_f64); global_675410_ab91b0_f64 = math_675410(value + value); }
