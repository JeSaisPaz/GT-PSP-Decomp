/* GT PSP EBOOT 0x0033c8b0 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033c8b0(Arg0Object_bd5893 *value)
{
  Frame_0033c8b0 frame;
  s32 state;
  state = GT_LOAD_FN(Vcall_0033c8b0_1, GT_LOAD_P(Vtable_0033c8b0_obj1, ((LocalView_p2_b12_01_0033c8b0_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_48)(GT_LOAD_P(void, value->voidptr_b0), value->u32_c0);
  if (state == 1)
  {
    frame.slot_18 = (u32) value->u16_938;
    frame.slot_20 = 0;
    frame.slot_1c = 0;
    GT_LOAD_FN(Vcall_0033c8b0_2, GT_LOAD_P(Vtable_0033c8b0_obj1, ((LocalView_p2_b12_01_0033c8b0_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_68)(GT_LOAD_P(void, value->voidptr_b0), 0x4e21, &frame.slot_20, 0xc, value->u32_c0, 1);
    value->u32_c0 = 0xffffffff;
  }
  else
    if ((state != 0) && (state < 0))
  {
    value->u32_c0 = 0xffffffff;
    value->u8_b8 = 1;
  }
  return;
}
