extern "C" double global_6f5610_79a700_f64;
extern "C" double global_6f5610_79a6f8_f64;
extern "C" double global_6f5610_ac12d8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6f5610(double);
extern "C" void __cdecl recover_6f5610() { double value = pow(global_6f5610_79a700_f64, global_6f5610_79a6f8_f64); global_6f5610_ac12d8_f64 = math_6f5610(value + value); }
