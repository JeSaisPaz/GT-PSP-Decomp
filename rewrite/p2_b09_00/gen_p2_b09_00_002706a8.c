/* GT PSP EBOOT 0x002706a8 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_002706a8(Arg0Object_78b684 *value, u8 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  Frame_002706a8 frame;
  s32 state;
  LocalView_p2_b09_00_002706a8_ptr *object_ptr;
  if ((GT_LOAD_P(void, value->voidptr_14) == 0) || ((state = GT_LOAD_FN(Vcall_002706a8_1, GT_LOAD_P(Vtable_002706a8_obj1, ((LocalView_p2_b09_00_002706a8_obj1 *) GT_LOAD_P(void, value->voidptr_14))->ptr_0)->ptr_28)(((LocalView_p2_b09_00_002706a8_obj1 *) GT_LOAD_P(void, value->voidptr_14)), object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7), state == 0)))
  {
    if (((void *) (&value->u32_14)) != object2)
    {
      FUN_00257ad8(object2, value->u32_14);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(void, value->voidptr_14);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004acc20);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(Vcall_002706a8_2, GT_LOAD_P(Vtable_002706a8_ptr, object_ptr->ptr_0)->ptr_60)(frame.slot_20, object_ptr);
    if (((void *) object2) != frame.slot_20)
    {
      FUN_8cdc_00257ad8(object2, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
  }
  return;
}
