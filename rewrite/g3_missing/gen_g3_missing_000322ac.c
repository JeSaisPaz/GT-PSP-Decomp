/* GT PSP EBOOT 0x000322ac - leaf helper */
#include "g3_missing.h"
u32 gen_g3_missing_000322ac(s32 *object, u32 value2, s32 value3, u32 value4, Arg4Object_2e0d5a *value5)
{
  Frame_000322ac frame;
  LocalView_g3_missing_000322ac_tmp *object_ptr;
  LocalView_g3_missing_000322ac_ptr *item_ptr;
  u8 *aux_ptr;
  u32 *temp_ptr;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    FUN_00294c1c(frame.slot_30, 4);
    temp_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_NestedView_000322ac_3, GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])->ptr_14);
    FUN_00283eec(gt_fpu_from_bits(value5->u32_c), &frame.slot_34);
    if (temp_ptr != (&frame.slot_34))
    {
      FUN_00257ad8(temp_ptr, frame.slot_34);
    }
    FUN_002579ec(&frame.slot_34);
    temp_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_g3_missing_NestedView_000322ac_3, GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])->ptr_14)) + 16);
    FUN_00283eec(gt_fpu_from_bits(value5->u32_10), &frame.slot_38);
    if (temp_ptr != (&frame.slot_38))
    {
      FUN_00257ad8(temp_ptr, frame.slot_38);
    }
    FUN_002579ec(&frame.slot_38);
    temp_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_g3_missing_NestedView_000322ac_3, GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])->ptr_14)) + 8);
    FUN_00283eec(gt_fpu_from_bits(value5->u32_14), &frame.slot_3c);
    if (temp_ptr != (&frame.slot_3c))
    {
      FUN_00257ad8(temp_ptr, frame.slot_3c);
    }
    FUN_002579ec(&frame.slot_3c);
    aux_ptr = ((u8 *) GT_LOAD_P(LocalView_g3_missing_NestedView_000322ac_3, GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])->ptr_14)) + 12;
    FUN_00283eec(gt_fpu_from_bits(value5->u32_18), &frame.slot_40);
    if (((void *) aux_ptr) != (&frame.slot_40))
    {
      FUN_00257ad8(aux_ptr, frame.slot_40);
    }
    FUN_002579ec(&frame.slot_40);
    if (((void *) object) != frame.slot_30)
    {
      FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0]));
    }
    return FUN_002579ec(frame.slot_30);
  }
  else
  {
    FUN_00294674(frame.slot_30, value4);
    item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_000322ac_3, GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])->ptr_14)->voidptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497798);
      object_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_000322ac_1, GT_LOAD_P(Vtable_000322ac_ptr, item_ptr->ptr_0)->ptr_54)(item_ptr));
    value5->u32_c = result;
    item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_000322ac_3, GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])->ptr_14)->voidptr_4);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497798);
      object_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_000322ac_1, GT_LOAD_P(Vtable_000322ac_ptr, item_ptr->ptr_0)->ptr_54)(item_ptr));
    value5->u32_10 = result;
    item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])) + 0x14)))) + 8))));
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497798);
      object_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_000322ac_1, GT_LOAD_P(Vtable_000322ac_ptr, item_ptr->ptr_0)->ptr_54)(item_ptr));
    object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0]);
    value5->u32_14 = result;
    if (GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0]) == 0)
    {
      FUN_00257b7c(gen_str_004977f0);
    }
    result = 0;
    if (3 < ((u32) ((object_ptr->s32_18 - object_ptr->s32_14) >> 2)))
    {
      item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_g3_missing_000322ac_ptr, frame.slot_30[0])) + 0x14)))) + 0xc))));
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_00497798);
        object_ptr = GT_LOAD_P(void, gen_ptr_00000000);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      }
      result = gt_fpu_bits(GT_LOAD_FN(Vcall_000322ac_1, GT_LOAD_P(Vtable_000322ac_ptr, item_ptr->ptr_0)->ptr_54)(item_ptr));
    }
    value5->u32_18 = result;
    return FUN_002579ec(frame.slot_30);
  }
}
