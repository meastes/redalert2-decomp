extern "C" double global_56d100_79a700_f64;
extern "C" double global_56d100_79a6f8_f64;
extern "C" double global_56d100_a6fcd0_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_56d100(double);
extern "C" void __cdecl recover_56d100() { double value = pow(global_56d100_79a700_f64, global_56d100_79a6f8_f64); global_56d100_a6fcd0_f64 = math_56d100(value + value); }
