/* GT PSP EBOOT 0x0016a0ec - leaf helper */
#include "p2r5_b05_00.h"
void p2r5_p2r5_b05_00_0016a0ec(s32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_0016a0ec frame;
  s32 word;
  u8 *aux_ptr;
  LocalView_p2r5_b05_00_0016a0ec_ptr2 *object_ptr;
  u32 *temp_ptr;
  (void) value2;
  FUN_1eba_00165244(&frame.slot_40, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    if (frame.slot_40 == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    FUN_00167260(&frame.slot_38, frame.slot_40);
    FUN_70d5_00294c1c(&frame.slot_3c, 4);
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a0ec_3, GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)->ptr_14);
    FUN_00283eec(&frame.slot_44, GenBitsF32(frame.slot_38));
    if (temp_ptr != (&frame.slot_44))
    {
      FUN_00257ad8(temp_ptr, frame.slot_44);
    }
    FUN_002579ec(&frame.slot_44);
    temp_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a0ec_3, GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)->ptr_14)) + 4);
    FUN_00283eec(&frame.slot_48, GenBitsF32(frame.slot_34));
    if (temp_ptr != (&frame.slot_48))
    {
      FUN_00257ad8(temp_ptr, frame.slot_48);
    }
    FUN_002579ec(&frame.slot_48);
    temp_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a0ec_3, GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)->ptr_14)) + 8);
    FUN_00283eec(&frame.slot_4c, GenBitsF32(frame.slot_30));
    if (temp_ptr != (&frame.slot_4c))
    {
      FUN_00257ad8(temp_ptr, frame.slot_4c);
    }
    FUN_002579ec(&frame.slot_4c);
    aux_ptr = ((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a0ec_3, GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)->ptr_14)) + 12;
    FUN_00283eec(&frame.slot_50, GenBitsF32(frame.slot_2c));
    if (((void *) aux_ptr) != (&frame.slot_50))
    {
      FUN_00257ad8(aux_ptr, frame.slot_50);
    }
    FUN_002579ec(&frame.slot_50);
    if (((void *) object) != (&frame.slot_3c))
    {
      FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c));
    }
  }
  else
  {
    if (value3 != 1)
      goto label_1;
    FUN_00294674(&frame.slot_3c, value4);
    frame.slot_38 = 0;
    frame.slot_34 = 0;
    frame.slot_30 = 0;
    frame.slot_2c = 0;
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a0ec_3, GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)->ptr_14)->voidptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e878);
      word = 0;
    }
    else
    {
      (void) word;
    }
    frame.slot_38 = gt_fpu_bits(GT_LOAD_FN(Vcall_0016a0ec_1, GT_LOAD_P(Vtable_0016a0ec_ptr2, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b05_00_NestedView_0016a0ec_3, GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)->ptr_14)->voidptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e878);
      word = 0;
    }
    else
    {
      (void) word;
    }
    frame.slot_34 = gt_fpu_bits(GT_LOAD_FN(Vcall_0016a0ec_1, GT_LOAD_P(Vtable_0016a0ec_ptr2, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)) + 0x14)))) + 8))));
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e878);
      word = 0;
    }
    else
    {
      (void) word;
    }
    frame.slot_30 = gt_fpu_bits(GT_LOAD_FN(Vcall_0016a0ec_1, GT_LOAD_P(Vtable_0016a0ec_ptr2, object_ptr->ptr_0)->ptr_54)(object_ptr));
    object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r5_b05_00_0016a0ec_ptr2, frame.slot_3c)) + 0x14)))) + 0xc))));
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e878);
      word = 0;
    }
    else
    {
      (void) word;
    }
    frame.slot_2c = gt_fpu_bits(GT_LOAD_FN(Vcall_0016a0ec_1, GT_LOAD_P(Vtable_0016a0ec_ptr2, object_ptr->ptr_0)->ptr_54)(object_ptr));
    if (frame.slot_40 == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    FUN_00167324(frame.slot_40, &frame.slot_38);
  }
  FUN_002579ec(&frame.slot_3c);
  label_1:
  FUN_4218_002579ec(&frame.slot_40);

  return;
}
