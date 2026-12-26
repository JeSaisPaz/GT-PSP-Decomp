/* GT PSP EBOOT 0x001ad4f0 - leaf helper */
#include "p2r8_b06_00.h"
void p2r8_p2r8_b06_00_001ad4f0(Arg0Object_77e560 *value, GT_PTR32(s32) *object2, void *value3)
{
  Frame_001ad4f0 frame;
  LocalView_p2r8_b06_00_001ad4f0_ptr *object_ptr;
  LocalView_p2r8_b06_00_001ad4f0_ptr2 *item_ptr;
  LocalView_p2r8_b06_00_001ad4f0_tmp *node_ptr;
  LocalView_p2r8_b06_00_001ad4f0_ptr3 *record_ptr;
  LocalView_p2r8_b06_00_001ad4f0_ptr4 *owner_ptr;
  s32 word;
  FUN_003304e0(gen_arru8_004f0a04);
  GT_STORE_P(frame.slot_70 , 0);
  GT_STORE_P(frame.slot_6c , 0);
  GT_STORE_P(frame.slot_68 , 0);
  FUN_003304e0(gen_arru8_004f0aa4);
  if (((void *) (&frame.slot_70)) != object2)
  {
    FUN_003f7b38(&frame.slot_70, object2);
  }
  FUN_0033057c(gen_arru8_004f0aa4);
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr3, frame.slot_6c);
  if (((void *) GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70)) != GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr3, frame.slot_6c))
  {
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70);
    do
    {
      FUN_5ca4_00257a28(record_ptr->s32_0);
      node_ptr = GT_LOAD_P(void, record_ptr->voidptr_0);
      record_ptr = ((void *) record_ptr) + 4;
      node_ptr->u32_138 = node_ptr->u32_138 | 0x200;
    }
    while (((void *) owner_ptr) != record_ptr);
  }
  frame.slot_40 = FUN_77e4_001a6910(value);
  FUN_001ab5e8(value, 0);
  FUN_001aba10(value, object2, value3);
  owner_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70);
  if (((void *) GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr3, frame.slot_6c)) != GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70))
  {
    record_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr3, frame.slot_6c);
    do
    {
      word = ((u32 *) record_ptr)[-1];
      record_ptr = ((void *) record_ptr) + (-4);
      GT_STORE_P(frame.slot_64 , (void *) gen_tbl_004cbd88);
      frame.slot_4c = 0;
      frame.slot_5c = 0;
      frame.slot_58 = 0;
      GT_STORE_P(frame.slot_54 , &frame.slot_5c);
      GT_STORE_P(frame.slot_50 , &frame.slot_5c);
      frame.slot_7c = FUN_001b5e60();
      object_ptr = FUN_003f5104(frame.slot_60, &frame.slot_7c);
      if ((((void *) object_ptr) == (&frame.slot_5c)) || (frame.slot_7c < ((u32) object_ptr->u32_10)))
      {
        frame.slot_78[1] = 0;
        frame.slot_78[0] = frame.slot_7c;
        object_ptr = FUN_003f59bc(frame.slot_60, object_ptr, frame.slot_78);
      }
      item_ptr = FUN_0035e344(0xc);
      item_ptr->u32_4 = gt_u32_from_ptr((const void *)gen_func_003f4a7c);
      GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004caa88);
      item_ptr->u32_8 = 0;
      GT_STORE_P(object_ptr->ptr_14 , item_ptr);
      GT_STORE_P(frame.slot_64 , (void *) gen_tbl_004caa78);
      frame.slot_48 = word;
      FUN_001a531c(value, &frame.slot_64);
      GT_LOAD_FN(Vcall_001ad4f0_1, GT_LOAD_P(Vtable_001ad4f0_obj1, ((LocalView_p2r8_b06_00_001ad4f0_obj1 *) GT_LOAD_P(void, record_ptr->voidptr_0))->ptr_0)->ptr_164)(GT_LOAD_P(void, record_ptr->voidptr_0), value);
      FUN_001a5314(value, &frame.slot_64);
      FUN_00257970(GT_LOAD_P(void, record_ptr->voidptr_0));
      GT_STORE_P(frame.slot_64 , (void *) gen_tbl_004caa78);
      FUN_001f982c(&frame.slot_64);
    }
    while (((void *) owner_ptr) != record_ptr);
  }
  thunk_FUN_00277e84();
  FUN_002492f8(gt_ptr_from_u32(gen_data_004f28e8));
  owner_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, value->ptr_bc);
  value->u32_108 = 0;
  value->u32_10c = 0;
  if (owner_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001ad4f0_1, GT_LOAD_P(Vtable_001ad4f0_ptr4, owner_ptr->ptr_0)->ptr_164)(owner_ptr, value);
    GT_LOAD_FN(Vcall_001ad4f0_1, GT_LOAD_P(Vtable_001ad4f0_obj2, ((LocalView_p2r8_b06_00_001ad4f0_obj2 *) GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, value->ptr_bc))->ptr_0)->ptr_160)(GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, value->ptr_bc), value);
  }
  FUN_70d5_001ab5e8(value, frame.slot_40);
  FUN_003f4b48(GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70), GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr3, frame.slot_6c), frame.slot_80);
  if (GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70) != 0)
  {
    thunk_FUN_2d65_00257c54(GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70), gt_ptr_from_u32((u32)(((((u8 *) GT_LOAD_P(void, frame.slot_68)) - ((u8 *) GT_LOAD_P(LocalView_p2r8_b06_00_001ad4f0_ptr4, frame.slot_70))) >> 2) << 2)), gt_ptr_from_u32(4));
  }
  FUN_0033057c(gen_arru8_004f0a04);
  return;
}
