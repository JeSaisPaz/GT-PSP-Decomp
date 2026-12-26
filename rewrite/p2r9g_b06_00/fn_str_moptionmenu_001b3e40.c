/* GT PSP EBOOT 0x001b3e40 - leaf helper */
#include "p2r9g_b06_00.h"
void fn_str_moptionmenu_001b3e40(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_001b3e40 frame;
  LocalView_p2r9g_b06_00_001b3e40_ptr *object_ptr;
  void *aux_ptr;
  s32 state;
  LocalView_p2r9g_b06_00_001b3e40_tmp3 *item_ptr;
  void *cursor;
  void *temp_ptr;
  (void) value;
  if (1 < value3)
  {
    FUN_001a7370(&frame.slot_3c, value4);
    FUN_00294674(&frame.slot_38, value4 + 4);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3e40_ptr, frame.slot_38);
    if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3e40_ptr, frame.slot_38) == 0)
    {
      FUN_00257b7c(gen_str_004a19ec);
      aux_ptr = 0;
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3e40_ptr, frame.slot_38))[5]);
    }
    temp_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, object_ptr->voidptr_18)) - ((u8 *) aux_ptr)) >> 2));
    aux_ptr = (void *) FUN_00331da0(temp_ptr);
    if (temp_ptr != 0)
    {
      cursor = 0;
      do
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3e40_ptr, frame.slot_38);
        if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3e40_ptr, frame.slot_38) == 0)
        {
          FUN_00257b7c(gen_str_004a19ec);
        }
        GT_LOAD_FN(Vcall_001b3e40_1, GT_LOAD_P(Vtable_001b3e40_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_34, object_ptr, cursor);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3e40_ptr, frame.slot_34);
        if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3e40_ptr, frame.slot_34) == 0)
        {
          FUN_00257b7c(gen_str_004a1908);
        }
        state = GT_LOAD_FN(Vcall_001b3e40_2, GT_LOAD_P(Vtable_001b3e40_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
        item_ptr = (LocalView_p2r9g_b06_00_001b3e40_tmp3 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) aux_ptr) + (u32) (__UINTPTR_TYPE__) cursor)));
        cursor = cursor + 1;
        item_ptr->u8_0 = state != 0;
        FUN_002579ec(&frame.slot_34);
      }
      while (temp_ptr != cursor);
    }
    FUN_001b2204(&frame.slot_40, value2);
    if (frame.slot_40 == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a1920, frame.slot_3c);
    }
    FUN_001b3cf8(frame.slot_40, frame.slot_3c, aux_ptr, temp_ptr);
    FUN_4202_002579ec(&frame.slot_40);
    FUN_00331254(aux_ptr);
    FUN_002579ec(&frame.slot_38);
    FUN_002579ec(&frame.slot_3c);
  }
  return;
}
