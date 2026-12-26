/* GT PSP EBOOT 0x00031ab8 - forward the reference store thunk. */
#include "r1_raceui.h"

extern u32 raceui_ref_store_00272ac4(GT_PTR32(void) *slot, GT_PTR32(void) *source);

u32 morganizer_getraceso_callee_1ab8(GT_PTR32(void) *slot, GT_PTR32(void) *source)
{
    return raceui_ref_store_00272ac4(slot, source);
}
