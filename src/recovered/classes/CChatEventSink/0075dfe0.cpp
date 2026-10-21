// 0x0075dfe0: function not yet identified
//
// Owner: CChatEventSink, stores the CChatEventSink vtable (constructor or destructor) (from RTTI/vtables).
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 * __fastcall FUN_0075dfe0(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0075dfe0 {

extern "C" __declspec(dllimport) undefined4 __stdcall InitializeCriticalSection(int);  // @ref __imp__InitializeCriticalSection@4=0079a1e8
extern "C" void* PTR_FUN_007af868;

undefined4 * __fastcall FUN_0075dfe0(undefined4 *param_1)
{
    param_1[1] = 0;
    InitializeCriticalSection((int)((LPCRITICAL_SECTION)(param_1 + 2)));
    *param_1 = (undefined4)(&PTR_FUN_007af868);
    return param_1;
}

}  // namespace seed_0075dfe0
