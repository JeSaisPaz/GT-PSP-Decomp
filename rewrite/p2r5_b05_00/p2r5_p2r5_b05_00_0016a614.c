/* GT PSP EBOOT 0x0016a614 - leaf helper */
#include "p2r5_b05_00.h"
void p2r5_p2r5_b05_00_0016a614(s32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_0016a614 frame;
  void *aux_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  LocalView_p2r5_b05_00_0016a614_tmp6 *object_ptr;
  u8 *temp_ptr;
  LocalView_p2r5_b05_00_0016a614_ptr2 *item_ptr;
  u32 *call_ptr;
  (void) value2;
  FUN_1eba_00165244(&frame.slot_40, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    if (frame.slot_40 == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    FUN_00162b20(frame.slot_40, &frame.slot_3c, &frame.slot_38, &frame.slot_34, &frame.slot_30);
    FUN_70d5_00294c1c(frame.slot_2c, 4);
    call_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a614_2, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])->ptr_14);
    FUN_00281b1c(&frame.slot_44, frame.slot_3c);
    if (call_ptr != (&frame.slot_44))
    {
      FUN_00257ad8(call_ptr, frame.slot_44);
    }
    FUN_002579ec(&frame.slot_44);
    call_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a614_2, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])->ptr_14)) + 4);
    FUN_00281b1c(&frame.slot_48, frame.slot_38);
    if (call_ptr != (&frame.slot_48))
    {
      FUN_00257ad8(call_ptr, frame.slot_48);
    }
    FUN_002579ec(&frame.slot_48);
    call_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a614_2, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])->ptr_14)) + 8);
    FUN_00281b1c(&frame.slot_4c, frame.slot_34);
    if (call_ptr != (&frame.slot_4c))
    {
      FUN_00257ad8(call_ptr, frame.slot_4c);
    }
    FUN_002579ec(&frame.slot_4c);
    temp_ptr = ((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a614_2, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])->ptr_14)) + 12;
    FUN_00281b1c(&frame.slot_50, frame.slot_30);
    if (((void *) temp_ptr) != (&frame.slot_50))
    {
      FUN_00257ad8(temp_ptr, frame.slot_50);
    }
    FUN_002579ec(&frame.slot_50);
    if (((void *) object) != frame.slot_2c)
    {
      FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0]));
    }
  }
  else
  {
    if (value3 != 1)
      goto label_1;
    FUN_00294674(frame.slot_2c, value4);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0]);
    if (GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049eadc);
      aux_ptr = 0;
    }
    else
    {
      aux_ptr = GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a614_2, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])->ptr_14);
    }
    if (((((u8 *) GT_LOAD_P(void, object_ptr->voidptr_18)) - ((u8 *) aux_ptr)) >> 2) == 4)
    {
      if (frame.slot_40 == 0)
      {
        FUN_00257b7c(gen_str_0049e880);
      }
      item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a614_2, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])->ptr_14)->voidptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_0049e878);
        object_ptr = 0;
      }
      else
      {
        (void) object_ptr;
      }
      result = GT_LOAD_FN(Vcall_0016a614_1, GT_LOAD_P(Vtable_0016a614_ptr2, item_ptr->ptr_0)->ptr_3c)(item_ptr);
      item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a614_2, GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])->ptr_14)) + 4))));
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_0049e878);
        object_ptr = 0;
      }
      else
      {
        (void) object_ptr;
      }
      call_result = GT_LOAD_FN(Vcall_0016a614_1, GT_LOAD_P(Vtable_0016a614_ptr2, item_ptr->ptr_0)->ptr_3c)(item_ptr);
      item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])) + 0x14)))) + 8))));
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_0049e878);
        object_ptr = 0;
      }
      else
      {
        (void) object_ptr;
      }
      out_value = GT_LOAD_FN(Vcall_0016a614_1, GT_LOAD_P(Vtable_0016a614_ptr2, item_ptr->ptr_0)->ptr_3c)(item_ptr);
      item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_0016a614_ptr2, frame.slot_2c[0])) + 0x14)))) + 0xc))));
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_0049e878);
        object_ptr = 0;
      }
      else
      {
        (void) object_ptr;
      }
      status_value = GT_LOAD_FN(Vcall_0016a614_1, GT_LOAD_P(Vtable_0016a614_ptr2, item_ptr->ptr_0)->ptr_3c)(item_ptr);
      FUN_001628d8(frame.slot_40, result, call_result, out_value, status_value);
    }
  }
  FUN_002579ec(frame.slot_2c);
  label_1:
  FUN_4218_002579ec(&frame.slot_40);

  return;
}
