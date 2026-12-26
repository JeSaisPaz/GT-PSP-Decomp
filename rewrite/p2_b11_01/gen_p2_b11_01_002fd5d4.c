/* GT PSP EBOOT 0x002fd5d4 - leaf helper */
#include "p2_b11_01.h"
void *gen_p2_b11_01_002fd5d4(Arg0Object_52f835 *value, u32 value2)
{
  Frame_002fd5d4 frame;
  void *aux_ptr;
  frame.slot_20[0] = value2;
  aux_ptr = FUN_00443338(GT_LOAD_P(s32, value->ptr_38), GT_LOAD_P(void, value->voidptr_3c), frame.slot_20);
  if (GT_LOAD_P(void, value->voidptr_3c) != aux_ptr)
  {
    return gt_ptr_from_u32(FUN_004431ac(&value->ptr_38, aux_ptr));
  }
  return aux_ptr;
}
