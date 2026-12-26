/* GT PSP EBOOT 0x001c44d8 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mupdatecontextpsp_001c44d8(Arg0Object_cf2f9c *object)
{
  Frame_001c44d8 frame;
  s32 state;
  FnPtr_001c44d8_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001c44d8_ptr, GT_LOAD_P(Vtable_001c44d8_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(frame.slot_1c, gen_str_004a2614, frame.slot_1f);
  (*word)(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  status = FUN_0017321c();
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
