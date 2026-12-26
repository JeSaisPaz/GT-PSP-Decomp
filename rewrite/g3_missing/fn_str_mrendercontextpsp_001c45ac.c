/* GT PSP EBOOT 0x001c45ac - leaf helper */
#include "g3_missing.h"
void fn_str_mrendercontextpsp_001c45ac(Arg0Object_0431fb *object)
{
  Frame_001c45ac frame;
  s32 state;
  FnPtr_001c45ac_ptr word;
  s32 status;
  word = (FnPtr_001c45ac_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001c45ac_ptr, GT_LOAD_P(Vtable_001c45ac_object, object->ptr_0)->ptr_108));
  FUN_00381eb8(frame.slot_1c, gen_str_004a2628, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_001a48b8();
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
