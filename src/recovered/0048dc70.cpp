extern "C" double global_48dc70_79a700_f64;
extern "C" double global_48dc70_79a6f8_f64;
extern "C" double global_48dc70_851990_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_48dc70(double);
extern "C" void __cdecl recover_48dc70() { double value = pow(global_48dc70_79a700_f64, global_48dc70_79a6f8_f64); global_48dc70_851990_f64 = math_48dc70(value + value); }
