extern "C" int g_595f80_a70d68_int;
extern "C" double g_595f80_a70d18_double;
extern "C" double g_595f80_a70d40_double;
extern "C" double __cdecl math_595f80(double);
extern "C" void __cdecl recover_595f80() { g_595f80_a70d40_double = math_595f80((double)(int)((unsigned int)g_595f80_a70d68_int * 2) / g_595f80_a70d18_double); }
