/* GT PSP EBOOT 0x00208338 - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_mbuttonreleaseevent_00208338(Arg0Object_f2a6be *object)
{
  Frame_00208338 frame;
  s32 state;
  FnPtr_00208338_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00208338_ptr, GT_LOAD_P(Vtable_00208338_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a5358, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_00208918();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_38));
  }
  object->s32_38 = status;
  return FUN_b23f_0038450c(object, gen_arru8_004f2f14, gen_code_00208424);
}
