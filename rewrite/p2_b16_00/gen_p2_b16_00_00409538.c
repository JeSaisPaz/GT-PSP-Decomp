/* GT PSP EBOOT 0x00409538 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_00409538(Arg0Object_9703b1 *value, Arg1Object_d30bc5 *object2)
{
  Frame_00409538 frame;
  u32 offset;
  s32 delta;
  LocalView_p2_b16_00_00409538_ptr *object_ptr;
  u32 *aux_ptr;
  u32 distance;
  distance = value->u32_8;
  if (((s32) distance) < 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_00409538_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_bc);
    GT_STORE_P(frame.slot_bc[0] , gen_tbl_004cbc90);
    FUN_001f609c(frame.slot_9c);
    FUN_001f609c(frame.slot_8c);
    delta = object_ptr->s32_4;
    distance = (delta - object_ptr->s32_0) >> 6;
    if (distance < 2)
    {
      fn_str_vector_m_fill_insert_003e4700(object_ptr, delta, 1 - distance, frame.slot_bc);
    }
    else
    {
      FUN_003e1cb8(object_ptr, object_ptr->s32_0 + 0x40, delta);
    }
    GT_STORE_P(frame.slot_bc[0] , gen_tbl_004cbc90);
    FUN_001f5b74(frame.slot_8c);
    FUN_001f5b74(frame.slot_9c);
    FUN_001d2684(frame.slot_bc);
    frame.slot_c0 = GT_LOAD_P(LocalView_p2_b16_00_00409538_ptr, value->ptr_c)->u32_0;
    GT_STORE_P(frame.slot_c8 , gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_cc , gen_tbl_004cbce0);
    frame.slot_c4 = 0xffffffff;
    fn_str_mfacecolorsection_001f4b2c(&frame.slot_cc, object2);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_c8) + (-0xc));
    GT_STORE_P(frame.slot_cc , gen_tbl_004c9990);
    if ((aux_ptr != gen_arru32_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_c8) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(aux_ptr, &frame.slot_d0);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_00409538_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_7c);
    GT_STORE_P(frame.slot_7c[0] , gen_tbl_004cbc90);
    FUN_001f609c(frame.slot_5c);
    FUN_001f609c(frame.slot_4c);
    offset = (object_ptr->s32_4 - object_ptr->s32_0) >> 6;
    if (distance < offset)
    {
      FUN_f4d7_003e1cb8(object_ptr, object_ptr->s32_0 + (distance * 0x40), gt_ptr_from_u32((u32) object_ptr->s32_4));
    }
    else
    {
      fn_str_vector_m_fill_insert_50e6_003e4700(object_ptr, object_ptr->s32_4, distance - offset, frame.slot_7c);
    }
    GT_STORE_P(frame.slot_7c[0] , gen_tbl_004cbc90);
    FUN_001f5b74(frame.slot_4c);
    FUN_001f5b74(frame.slot_5c);
    FUN_001d2684(frame.slot_7c);
    offset = 0;
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_00409538_ptr, value->ptr_c);
    while (1)
    {
      GT_STORE_P(frame.slot_c8 , gen_arru8_00570fdc);
      frame.slot_c0 = object_ptr->s32_0 + (offset * 0x40);
      frame.slot_c4 = 0xffffffff;
      GT_STORE_P(frame.slot_cc , gen_tbl_004cbce0);
      offset = offset + 1;
      GT_LOAD_FN(Vcall_00409538_1, GT_LOAD_P(Vtable_00409538_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_cc, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_cc , gen_tbl_004c9990);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_c8) + (-0xc));
      if (aux_ptr != gen_arru32_00570fd0)
      {
        delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_c8) + (-4), 0xffffffff);
        if (delta < 1)
        {
          FUN_0038142c(aux_ptr, frame.slot_cf);
        }
      }
      if (distance == offset)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b16_00_00409538_ptr, value->ptr_c);
    }

  }
  return;
}
