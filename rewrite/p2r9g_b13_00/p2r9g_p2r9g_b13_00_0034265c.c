/* GT PSP EBOOT 0x0034265c - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_0034265c(Arg0Object_949a75 *object, Arg1Object_cc0adb *object2, s8 value3)
{
  Frame_0034265c frame;
  s32 offset;
  u32 delta;
  u16 *aux_ptr;
  s32 state;
  u16 *temp_ptr;
  temp_ptr = (u16 *) (((u8 *) object) + 0x8d);
  FUN_0033ba98(frame.slot_38);
  frame.slot_3c = 0x2400;
  offset = sceNetAdhocPtpRecv_00476e30(object2->u32_0, temp_ptr, &frame.slot_3c, 0, 1);
  if ((((offset != (-0x7fbef8f7)) && ((-1) < offset)) && (value3 == '\0')) && ((FUN_0033b7cc(frame.slot_38, ((u8 *) object2) + 0x1a), object->s32_4 != 0)))
  {
    if (object2->u32_34 != 0)
    {
      FUN_00375bac((void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object2->voidptr_34)) + (u32) (__UINTPTR_TYPE__) temp_ptr))), temp_ptr, frame.slot_3c);
      FUN_00375a88(temp_ptr, GT_LOAD_P(u32, object2->ptr_40), object2->u32_34);
      offset = object2->u32_34;
      object2->u32_34 = 0;
      frame.slot_3c = offset + frame.slot_3c;
    }
    offset = 0;
    aux_ptr = temp_ptr;
    do
    {
      state = frame.slot_3c - offset;
      delta = ((*aux_ptr) + 0x1c) & 0xffff;
      offset = offset + delta;
      if (state < ((s32) delta))
      {
        if (object2->u32_34 == 0)
        {
          object2->u32_34 = state;
          FUN_8369_00375a88(GT_LOAD_P(u32, object2->ptr_40), aux_ptr, state);
          return;
        }
        return;
      }
      GT_LOAD_FN(Vcall_0034265c_1, GT_LOAD_P(Vtable_0034265c_object, object->ptr_0)->ptr_b0)(object, frame.slot_38, aux_ptr, delta);
      aux_ptr = (u16 *) (((u8 *) temp_ptr) + offset);
    }
    while (offset < frame.slot_3c);
  }
  return;
}
