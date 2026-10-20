extern "C" double global_728c80_79a700_f64;
extern "C" double global_728c80_79a6f8_f64;
extern "C" double global_728c80_b25788_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_728c80(double);
extern "C" void __cdecl recover_728c80() { double value = pow(global_728c80_79a700_f64, global_728c80_79a6f8_f64); global_728c80_b25788_f64 = math_728c80(value + value); }
