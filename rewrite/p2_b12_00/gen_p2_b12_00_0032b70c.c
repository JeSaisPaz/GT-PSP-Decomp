/* GT PSP EBOOT 0x0032b70c - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0032b70c(Arg0Object_639a3f *value, u32 value2)
{
  Frame_0032b70c frame;
  frame.slot_2c = 0;
  frame.slot_28 = 0;
  frame.slot_24 = 0;
  frame.slot_20 = 0;
  frame.slot_1c = 0;
  frame.slot_30 = value2;
  FUN_003304e0(((void *) value) + 0x8fc);
  if (GT_LOAD_FN(Vcall_0032b70c_1, value->ptr_14) != 0)
  {
    GT_LOAD_FN(Vcall_0032b70c_1, value->ptr_14)(&frame.slot_30, value->u32_18);
  }
  return FUN_0033057c(((void *) value) + 0x8fc);
}
