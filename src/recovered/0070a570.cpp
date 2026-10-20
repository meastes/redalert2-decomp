extern "C" int g_70a570_ad0600_int;
extern "C" double g_70a570_ad05b0_double;
extern "C" double g_70a570_ad05d8_double;
extern "C" double __cdecl math_70a570(double);
extern "C" void __cdecl recover_70a570() { g_70a570_ad05d8_double = math_70a570((double)(int)((unsigned int)g_70a570_ad0600_int * 2) / g_70a570_ad05b0_double); }
