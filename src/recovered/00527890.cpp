extern "C" double global_527890_79a700_f64;
extern "C" double global_527890_79a6f8_f64;
extern "C" double global_527890_a52528_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_527890(double);
extern "C" void __cdecl recover_527890() { double value = pow(global_527890_79a700_f64, global_527890_79a6f8_f64); global_527890_a52528_f64 = math_527890(value + value); }
