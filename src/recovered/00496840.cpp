extern "C" double global_496840_79a700_f64;
extern "C" double global_496840_79a6f8_f64;
extern "C" double global_496840_852410_f64;
extern "C" double __cdecl pow(double,double);
#pragma intrinsic(pow)
extern "C" double __cdecl math_496840(double);
extern "C" void __cdecl recover_496840() { double value = pow(global_496840_79a700_f64, global_496840_79a6f8_f64); global_496840_852410_f64 = math_496840(value + value); }
