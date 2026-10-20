extern "C" double global_42d790_79a700_f64;
extern "C" double global_42d790_79a6f8_f64;
extern "C" double global_42d790_84e8b8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_42d790(double);
extern "C" void __cdecl recover_42d790() { double value = pow(global_42d790_79a700_f64, global_42d790_79a6f8_f64); global_42d790_84e8b8_f64 = math_42d790(value + value); }
