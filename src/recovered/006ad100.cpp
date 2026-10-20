extern "C" double global_6ad100_79a700_f64;
extern "C" double global_6ad100_79a6f8_f64;
extern "C" double global_6ad100_abfdb8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6ad100(double);
extern "C" void __cdecl recover_6ad100() { double value = pow(global_6ad100_79a700_f64, global_6ad100_79a6f8_f64); global_6ad100_abfdb8_f64 = math_6ad100(value + value); }
