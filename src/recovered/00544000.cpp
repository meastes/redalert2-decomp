extern "C" double global_544000_79a700_f64;
extern "C" double global_544000_79a6f8_f64;
extern "C" double global_544000_a6f240_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_544000(double);
extern "C" void __cdecl recover_544000() { double value = pow(global_544000_79a700_f64, global_544000_79a6f8_f64); global_544000_a6f240_f64 = math_544000(value + value); }
