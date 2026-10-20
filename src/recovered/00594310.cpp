extern "C" double global_594310_79a700_f64;
extern "C" double global_594310_79a6f8_f64;
extern "C" double global_594310_a70c68_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_594310(double);
extern "C" void __cdecl recover_594310() { double value = pow(global_594310_79a700_f64, global_594310_79a6f8_f64); global_594310_a70c68_f64 = math_594310(value + value); }
