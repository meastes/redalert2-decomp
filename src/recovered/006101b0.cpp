extern "C" double global_6101b0_79a700_f64;
extern "C" double global_6101b0_79a6f8_f64;
extern "C" double global_6101b0_a766a8_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_6101b0(double);
extern "C" void __cdecl recover_6101b0() { double value = pow(global_6101b0_79a700_f64, global_6101b0_79a6f8_f64); global_6101b0_a766a8_f64 = math_6101b0(value + value); }
