extern "C" double global_413800_79a700_f64;
extern "C" double global_413800_79a6f8_f64;
extern "C" double global_413800_83c480_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_413800(double);
extern "C" void __cdecl recover_413800() { double value = pow(global_413800_79a700_f64, global_413800_79a6f8_f64); global_413800_83c480_f64 = math_413800(value + value); }
