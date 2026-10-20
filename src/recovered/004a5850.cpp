extern "C" double global_4a5850_79a700_f64;
extern "C" double global_4a5850_79a6f8_f64;
extern "C" double global_4a5850_852a08_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_4a5850(double);
extern "C" void __cdecl recover_4a5850() { double value = pow(global_4a5850_79a700_f64, global_4a5850_79a6f8_f64); global_4a5850_852a08_f64 = math_4a5850(value + value); }
