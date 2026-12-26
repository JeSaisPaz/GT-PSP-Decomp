/* GT PSP EBOOT 0x002590bc - leaf helper */
#include "g2x_extra.h"
void fn_str_variable_002590bc(Arg0Object_dd321d *object)
{
  Frame_002590bc frame;
  s32 state;
  FnPtr_002590bc_ptr word;
  s32 status;
  word = (FnPtr_002590bc_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_002590bc_ptr, GT_LOAD_P(Vtable_002590bc_object, object->ptr_0)->ptr_108));
  FUN_b23f_00381eb8(frame.slot_1c, gen_str_004ac060, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00272a94();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  return;
}
