/* GT PSP EBOOT 0x001d8564 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mimageshape_001d8564(s32 *object, u32 value2, s32 value3, Arg3Object_1e05b6 *object4)
{
  Frame_001d8564 frame;
  LocalView_b07_proj_r2_01_001d8564_ptr *object_ptr;
  s32 state;
  LocalView_b07_proj_r2_01_001d8564_ptr2 *item_ptr;
  LocalView_b07_proj_r2_01_001d8564_ptr3 *node_ptr;
  s32 status;
  u32 *aux_ptr;
  s32 mode;
  s32 offset;
  (void) value2;
  FUN_001d73b4(frame.slot_5c, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    FUN_00294c1c(frame.slot_50, 4);
    if (frame.slot_5c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    object_ptr = FUN_001d68fc(frame.slot_5c[0]);
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr2, frame.slot_50[0])->voidptr_14);
    FUN_00283eec(&frame.slot_60, GenBitsF32(object_ptr->u32_0));
    if (aux_ptr != (&frame.slot_60))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_60);
    }
    FUN_002579ec(&frame.slot_60);
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr2, frame.slot_50[0])->voidptr_14)) + 4);
    FUN_00283eec(&frame.slot_64, GenBitsF32(object_ptr->u32_4));
    if (aux_ptr != (&frame.slot_64))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_64);
    }
    FUN_002579ec(&frame.slot_64);
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr2, frame.slot_50[0])->voidptr_14)) + 8);
    FUN_00283eec(&frame.slot_68, GenBitsF32(object_ptr->u32_8));
    if (aux_ptr != (&frame.slot_68))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_68);
    }
    FUN_002579ec(&frame.slot_68);
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr2, frame.slot_50[0])->voidptr_14)) + 0xc);
    FUN_00283eec(&frame.slot_6c, GenBitsF32(object_ptr->u32_c));
    if (aux_ptr != (&frame.slot_6c))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_6c);
    }
    FUN_002579ec(&frame.slot_6c);
    if (((void *) object) != frame.slot_50)
    {
      FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr2, frame.slot_50[0]));
    }
    FUN_002579ec(frame.slot_50);
  }
  else
    if (value3 == 1)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr3, object4->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a34f8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(Vcall_001d8564_1, GT_LOAD_P(Vtable_001d8564_ptr2, item_ptr->ptr_0)->ptr_7c)(item_ptr);
    GT_STORE_P(frame.slot_50[0] , (LocalView_b07_proj_r2_01_001d8564_ptr2 *) 0x3f800000);
    GT_STORE_P(frame.slot_50[4] , (LocalView_b07_proj_r2_01_001d8564_ptr2 *) 0xffffffff);
    GT_STORE_P(frame.slot_50[3] , (LocalView_b07_proj_r2_01_001d8564_ptr2 *) 0x3f800000);
    GT_STORE_P(frame.slot_50[2] , (LocalView_b07_proj_r2_01_001d8564_ptr2 *) 0x3f800000);
    GT_STORE_P(frame.slot_50[1] , (LocalView_b07_proj_r2_01_001d8564_ptr2 *) 0x3f800000);
    if (state == 0)
    {
      label_1:
      status = frame.slot_5c[0];

    }
    else
    {
      item_ptr = (void *) frame.slot_50;
      offset = 0;
      do
      {
        node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr3, object4->ptr_0);
        if (node_ptr == 0)
        {
          FUN_00257b7c(gen_str_004a34f8);
        }
        mode = offset + 1;
        GT_LOAD_FN(Vcall_001d8564_2, GT_LOAD_P(Vtable_001d8564_ptr3, node_ptr->ptr_0)->ptr_84)(&frame.slot_70, node_ptr, offset);
        node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr3, frame.slot_70);
        if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8564_ptr3, frame.slot_70) == 0)
        {
          FUN_00257b7c(gen_str_004a34f8);
        }
        offset = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8564_1_f, GT_LOAD_P(Vtable_001d8564_ptr3, node_ptr->ptr_0)->ptr_54)(node_ptr));
        item_ptr->s32_0 = offset;
        FUN_002579ec(&frame.slot_70);
        item_ptr = ((void *) item_ptr) + 4;
        if (state == mode)
          goto label_1;
        status = frame.slot_5c[0];
        offset = mode;
      }
      while (mode != 4);
    }
    if (status == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_001d75cc(status, frame.slot_50);
  }
  return FUN_4202_002579ec(frame.slot_5c);
}
