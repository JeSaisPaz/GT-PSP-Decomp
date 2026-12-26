/* GT PSP EBOOT 0x00229764 - leaf helper */
#include "g2m_b08.h"
void fn_str_mpdinetworkuserid_00229764(u32 value, u32 value2, s32 value3, Arg3Object_4d8ee6 *object4)
{
  Frame_00229764 frame;
  u32 result;
  s32 state;
  LocalView_g2m_b08_00229764_ptr *object_ptr;
  (void) value;
  if (0 < value3)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00229764_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a82a0);
    }
    GT_LOAD_FN(Vcall_00229764_1, GT_LOAD_P(Vtable_00229764_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_18, object_ptr);
    FUN_00229338(&frame.slot_1c, value2);
    if (frame.slot_1c == 0)
    {
      FUN_00257b7c(gen_str_004a82a8);
    }
    result = FUN_002291b8(frame.slot_1c);
    FUN_00305660(result, GT_LOAD_P(u8, frame.slot_18[0]));
    FUN_4202_002579ec(&frame.slot_1c);
    if (((GT_LOAD_P(u8, frame.slot_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_18[0]) + (-0xc), frame.slot_20);
    }
  }
  return;
}
