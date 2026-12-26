/* GT PSP EBOOT 0x0033e57c - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033e57c(Arg0Object_bc9956 *value, u32 value2, void *value3)
{
  Frame_0033e57c frame;
  (void) value2;
  thunk_FUN_0033b7cc(frame.slot_30, value3);
  FUN_0033ba3c(frame.slot_30, 0x4e9c);
  GT_LOAD_FN(Vcall_0033e57c_1, GT_LOAD_P(Vtable_0033e57c_obj1, ((LocalView_p2_b12_01_0033e57c_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_60)(GT_LOAD_P(void, value->voidptr_b0), 0x2714, ((void *) value) + 0x990, 0x348, frame.slot_30, 1);
  return;
}
