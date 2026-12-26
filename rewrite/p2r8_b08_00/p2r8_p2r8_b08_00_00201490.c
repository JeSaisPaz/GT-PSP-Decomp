/* GT PSP EBOOT 0x00201490 - leaf helper */
#include "p2r8_b08_00.h"
void p2r8_p2r8_b08_00_00201490(Arg0Object_306dcb *object, Arg1Object_9d3597 *value2)
{
  u8 word;
  LocalView_p2r8_b08_00_00201490_tmp *object_ptr;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  s32 state;
  delta = 0;
  offset = 0;
  while (1)
  {
    state = GT_LOAD_FN(Vcall_00201490_1, GT_LOAD_P(Vtable_00201490_object, object->ptr_0)->ptr_1c8)(object);
    word = state <= offset;
    offset = offset + 1;
    if (word)
      break;
    object_ptr = (LocalView_p2r8_b08_00_00201490_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b08_00_00201490_tmp, object->ptr_a8)) + delta);
    aux_ptr = ((void *) object_ptr) + 0x20;
    delta = delta + 0x60;
    if (value2 != aux_ptr)
    {
      FUN_597e_001601c4(aux_ptr, value2);
      object_ptr->u32_30 = value2->u32_10;
    }
  }

  return;
}
