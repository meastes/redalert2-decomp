extern "C" double global_40f720_79a700_f64;
extern "C" double global_40f720_79a6f8_f64;
extern "C" double global_40f720_839b50_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_40f720(double);
extern "C" void __cdecl recover_40f720() { double value = pow(global_40f720_79a700_f64, global_40f720_79a6f8_f64); global_40f720_839b50_f64 = math_40f720(value + value); }
