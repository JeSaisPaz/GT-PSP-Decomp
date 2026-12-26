/* GT PSP EBOOT 0x0017ba08 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017ba08(Arg0Object_a4dcdf *value, Arg1Object_067bce *object2)
{
  Frame_0017ba08 frame;
  LocalView_p2r2_b05_00_0017ba08_ptr *object_ptr;
  s32 state;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_0017ba08_ptr, value->ptr_1f0);
  if (object_ptr == 0)
  {
    if (value->u8_205 != '\0')
    {
      GT_LOAD_FN(Vcall_0017ba08_1, GT_LOAD_P(Vtable_0017ba08_object2, object2->ptr_0)->ptr_110)(object2, 0);
      value->f32_1a4 = value->f32_224;
      value->f32_1a8 = value->f32_230;
      FUN_0017ff74(((void *) value) + 0xf0, object2);
      FUN_0017b134(frame.slot_2c, value);
      FUN_001a5478(object2, frame.slot_2c);
      if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), frame.slot_30);
      }
      FUN_0017f440(((void *) value) + 0xf0);
      GT_LOAD_FN(Vcall_0017ba08_2, GT_LOAD_P(Vtable_0017ba08_object2, object2->ptr_0)->ptr_114)(object2, 0);
    }
  }
  else
  {
    GT_LOAD_FN(Vcall_0017ba08_2, GT_LOAD_P(Vtable_0017ba08_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, object2);
  }
  return;
}
