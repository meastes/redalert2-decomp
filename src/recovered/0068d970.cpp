extern "C" double global_68d970_79a700_f64;
extern "C" double global_68d970_79a6f8_f64;
extern "C" double global_68d970_abd410_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_68d970(double);
extern "C" void __cdecl recover_68d970() { double value = pow(global_68d970_79a700_f64, global_68d970_79a6f8_f64); global_68d970_abd410_f64 = math_68d970(value + value); }
