/* GT PSP EBOOT 0x0032b690 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0032b690(Arg0Object_5ef958 *value)
{
  Frame_0032b690 frame;
  GT_STORE_P(frame.slot_1c , ((void *) value) + 0x12a8);
  frame.slot_30 = 0xe;
  frame.slot_20 = 4;
  frame.slot_2c = 0;
  frame.slot_28 = 0;
  frame.slot_24 = 0;
  FUN_003304e0(((void *) value) + 0x8fc);
  if (GT_LOAD_FN(Vcall_0032b690_1, value->ptr_14) != 0)
  {
    GT_LOAD_FN(Vcall_0032b690_1, value->ptr_14)(&frame.slot_30, value->u32_18);
  }
  FUN_0033057c(((void *) value) + 0x8fc);
  return;
}
