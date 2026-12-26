/* GT PSP EBOOT 0x0010792c - leaf helper */
#include "p2r9s_b04_00.h"
void *p2r9s_p2r9s_b04_00_0010792c(Arg0Object_f409b9 *object, Arg1Object_9b66dc *object2, GT_PTR32(GT_PTR32(u8)) *object3)
{
  Frame_0010792c frame;
  LocalView_p2r9s_b04_00_0010792c_tmp *object_ptr;
  s32 state;
  u32 result;
  GT_PTR32(GT_PTR32(u8)) *aux_ptr;
  LocalView_p2r9s_b04_00_0010792c_ptr2 *item_ptr;
  aux_ptr = 0;
  item_ptr = (void *) (&object->u32_20);
  FUN_002eec0c(GT_LOAD_P(void, object->voidptr_0), object2, 0);
  FUN_002ee864(GT_LOAD_P(void, object->voidptr_0));
  FUN_002f7ef4();
  FUN_00354874(0x77);
  FUN_00354874(0x69);
  FUN_00350fb8(0x65);
  FUN_00350fb8(0x66);
  FUN_00350fb8(0x67);
  FUN_00350fb8(0x68);
  FUN_00354874(100);
  FUN_00353744(0, 0xffffffff);
  FUN_00353278(1, 2);
  FUN_00354874(0x78);
  FUN_00350fb8(0x8002);
  FUN_00350fb8(0x6f);
  FUN_00350fb8(2);
  FUN_00354874(0x70);
  FUN_00354a74(1);
  FUN_00354ad0(1, 1, 1, 1);
  FUN_0035477c(GenBitsF32((u32) 0x3e008081), 6);
  FUN_003544d0(0x400, 0x306, 0x307);
  FUN_003547a8(5);
  FUN_00353750(3, 0);
  FUN_0034f844(GenBitsF32((u32) 0x3f800000));
  FUN_003541bc(GenBitsF32((u32) 0x3f800000));
  FUN_002ed308(object->u32_20, &frame.slot_d4);
  FUN_003541f4(gt_fpu_from_bits(frame.slot_d4), gt_fpu_from_bits(frame.slot_d0), gt_fpu_from_bits(frame.slot_cc), 0.0f);
  object_ptr = GT_LOAD_P(void, gen_ptr_004fbaac);
  if (object->u32_5c != 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_44);
  }
  GT_STORE_P(frame.slot_c8 , (void *) gen_tbl_004d31a8);
  frame.slot_c0 = 0;
  frame.slot_bc = 0.0f;
  frame.slot_b8 = 0.0f;
  frame.slot_b4 = 0;
  frame.slot_b0 = 0;
  GT_STORE_P(frame.slot_c4 , (void *) aux_ptr);
  state = FUN_003d6df8(gen_arru8_004e5f74);
  if ((state != 0) && (GenMulF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object_ptr->f32_f0)), 1e-06f) < 0.017166667f))
  {
    frame.slot_b8 = 0.0f;
    gen_u8_004d97f0 = gen_u8_004d97f0 != '\x01';
    frame.slot_bc = 0.0f;
    if ((u8) gen_u8_004d97f0)
    {
      frame.slot_b8 = GenDivF(0.5f, gt_fpu_cvt_s_w(GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010792c_1, object2->ptr_0)->s32_1c));
      frame.slot_bc = GenDivF(0.5f, gt_fpu_cvt_s_w(GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010792c_1, object2->ptr_0)->s32_18));
    }
    aux_ptr = &frame.slot_c8;
  }
  if (object3 == 0)
  {
    result = item_ptr->u32_0;
  }
  else
  {
    if (aux_ptr != 0)
    {
      ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (*((GenCode ) GT_LOAD_P(u8, (GT_LOAD_P(GT_PTR32(u8), *object3))[0xc])))))(object3, aux_ptr);
      aux_ptr = object3;
    }
    result = item_ptr->u32_0;
  }
  FUN_002ed254(result, aux_ptr);
  GT_STORE_P(frame.slot_e0 , (void *) gen_tbl_004d3240);
  frame.slot_d8 = 0;
  GT_STORE_P(frame.slot_dc , (void *) aux_ptr);
  FUN_650c_002ed254(object->u32_10, &frame.slot_e0);
  if (aux_ptr != 0)
  {
    ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (*((GenCode ) GT_LOAD_P(u8, (GT_LOAD_P(GT_PTR32(u8), *aux_ptr))[2])))))(frame.slot_60, aux_ptr);
    FUN_0034a734(((void *) object) + 0x60, frame.slot_60);
    ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (*((GenCode ) GT_LOAD_P(u8, (GT_LOAD_P(GT_PTR32(u8), *aux_ptr))[3])))))(frame.slot_a0, aux_ptr);
    FUN_0034a734(((void *) object) + 0xa0, frame.slot_a0);
  }
  result = object->u32_34;
  FUN_002ed274(item_ptr->u32_0, result);
  FUN_002ed274(object->u32_10, result);
  FUN_003547f8(0);
  FUN_003547d0(2);
  GT_LOAD_FN(Vcall_0010792c_1, GT_LOAD_P(Vtable_0010792c_obj1, ((LocalView_p2r9s_b04_00_0010792c_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_0))->ptr_0)->ptr_0)(GT_LOAD_P(void, item_ptr->voidptr_0), object->u32_0);
  FUN_0035311c(0x481);
  FUN_002f7f3c();
  FUN_00350fb8(2);
  FUN_00350fb8(0x6c);
  GT_STORE_P(frame.slot_e0 , (void *) gen_tbl_004d3310);
  FUN_002f084c(&frame.slot_e0);
  GT_STORE_P(frame.slot_c8 , (void *) gen_tbl_004d3310);
  return FUN_002f084c(&frame.slot_c8);
}
