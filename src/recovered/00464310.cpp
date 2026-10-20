extern "C" double global_464310_79a700_f64;
extern "C" double global_464310_79a6f8_f64;
extern "C" double global_464310_850370_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_464310(double);
extern "C" void __cdecl recover_464310() { double value = pow(global_464310_79a700_f64, global_464310_79a6f8_f64); global_464310_850370_f64 = math_464310(value + value); }
