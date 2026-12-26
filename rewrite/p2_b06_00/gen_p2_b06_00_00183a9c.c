/* GT PSP EBOOT 0x00183a9c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_00183a9c(Arg0Object_cde8df *value, Arg1Object_31be15 *object2)
{
  Frame_00183a9c frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_2c[0] , gen_arru8_00570fdc);
  state = FUN_1250_00183a74(value, frame.slot_2c);
  if (state == 0x100)
  {
    FUN_6c6e_003815e0(((void *) object2) + 4, frame.slot_2c);
    GT_LOAD_FN(Vcall_00183a9c_1, GT_LOAD_P(Vtable_00183a9c_object2, object2->ptr_0)->ptr_8)(object2, value);
  }
  else
    if (state == 0x5b)
  {
    FUN_6c6e_00183a74(value, frame.slot_2c);
    state = FUN_00373bfc(GT_LOAD_P(u8, frame.slot_2c[0]));
    FUN_6c6e_00183a74(value, frame.slot_2c);
    FUN_6c6e_00183a74(value, frame.slot_2c);
    object2->s32_8 = state;
    GT_LOAD_FN(Vcall_00183a9c_1, GT_LOAD_P(Vtable_00183a9c_object2, object2->ptr_0)->ptr_8)(object2, value);
    FUN_8cdc_0018282c(value, 1);
  }
  else
    if (state == 0x7d)
  {
    value->u32_34 = 0x103;
  }
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_30);
  }
  return;
}
