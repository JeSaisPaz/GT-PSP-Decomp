/* GT PSP EBOOT 0x002fd57c - leaf helper */
#include "p2_b11_01.h"
void gen_p2_b11_01_002fd57c(Arg0Object_37085c *value, u32 value2)
{
  Frame_002fd57c frame;
  void *aux_ptr;
  frame.slot_20[0] = value2;
  aux_ptr = FUN_00443208(GT_LOAD_P(s32, value->ptr_a8), GT_LOAD_P(void, value->voidptr_ac), frame.slot_20);
  if (GT_LOAD_P(void, value->voidptr_ac) != aux_ptr)
  {
    FUN_00443150(&value->ptr_a8, aux_ptr);
  }
  return;
}
