extern "C" double global_436aa0_79a700_f64;
extern "C" double global_436aa0_79a6f8_f64;
extern "C" double global_436aa0_84ec28_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_436aa0(double);
extern "C" void __cdecl recover_436aa0() { double value = pow(global_436aa0_79a700_f64, global_436aa0_79a6f8_f64); global_436aa0_84ec28_f64 = math_436aa0(value + value); }
