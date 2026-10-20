extern "C" double global_52ef70_79a700_f64;
extern "C" double global_52ef70_79a6f8_f64;
extern "C" double global_52ef70_a6e3c8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_52ef70(double);
extern "C" void __cdecl recover_52ef70() { double value = pow(global_52ef70_79a700_f64, global_52ef70_79a6f8_f64); global_52ef70_a6e3c8_f64 = math_52ef70(value + value); }
