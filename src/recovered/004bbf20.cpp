extern "C" double global_4bbf20_79a700_f64;
extern "C" double global_4bbf20_79a6f8_f64;
extern "C" double global_4bbf20_865de0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4bbf20(double);
extern "C" void __cdecl recover_4bbf20() { double value = pow(global_4bbf20_79a700_f64, global_4bbf20_79a6f8_f64); global_4bbf20_865de0_f64 = math_4bbf20(value + value); }
