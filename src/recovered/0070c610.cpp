extern "C" double global_70c610_79a700_f64;
extern "C" double global_70c610_79a6f8_f64;
extern "C" double global_70c610_ad0638_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_70c610(double);
extern "C" void __cdecl recover_70c610() { double value = pow(global_70c610_79a700_f64, global_70c610_79a6f8_f64); global_70c610_ad0638_f64 = math_70c610(value + value); }
