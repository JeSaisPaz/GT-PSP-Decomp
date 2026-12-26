/* GT PSP EBOOT 0x003f16e4 - leaf helper */
#include "p2_b15_01.h"
void gen_p2_b15_01_003f16e4(Arg0Object_3ba153 *value, Arg1Object_6d6f23 *object2)
{
  Frame_003f16e4 frame;
  s32 offset;
  s32 delta;
  LocalView_p2_b15_01_003f16e4_ptr *object_ptr;
  u32 *aux_ptr;
  u32 distance;
  u32 stride;
  stride = value->u32_8;
  if (((s32) stride) < 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003f16e4_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_8c);
    GT_STORE_P(frame.slot_8c[0] , gen_tbl_004ca6e0);
    frame.slot_6c = 0;
    frame.slot_68 = 0;
    offset = object_ptr->s32_4;
    delta = (offset - object_ptr->s32_0) >> 3;
    if (((u32) (delta * (-0x33333333))) < 2)
    {
      fn_str_vector_m_fill_insert_003e2db8(object_ptr, offset, (delta * 0x33333333) + 1, frame.slot_8c);
    }
    else
    {
      FUN_003e1dc0(object_ptr, object_ptr->s32_0 + 0x28, offset);
    }
    GT_STORE_P(frame.slot_8c[0] , gen_tbl_004ca6e0);
    FUN_001d2684(frame.slot_8c);
    frame.slot_90 = GT_LOAD_P(LocalView_p2_b15_01_003f16e4_ptr, value->ptr_c)->u32_0;
    GT_STORE_P(frame.slot_98 , gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_9c , gen_tbl_004ca718);
    frame.slot_94 = 0xffffffff;
    fn_str_mscalarsection_0019d6cc(&frame.slot_9c, object2);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_98) + (-0xc));
    GT_STORE_P(frame.slot_9c , gen_tbl_004c9990);
    if ((aux_ptr != gen_arru32_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_98) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(aux_ptr, &frame.slot_a0);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003f16e4_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_64);
    GT_STORE_P(frame.slot_64[0] , gen_tbl_004ca6e0);
    frame.slot_44 = 0;
    frame.slot_40 = 0;
    delta = (object_ptr->s32_4 - object_ptr->s32_0) >> 3;
    if (stride < ((u32) (delta * (-0x33333333))))
    {
      FUN_f4d7_003e1dc0(object_ptr, object_ptr->s32_0 + (stride * 0x28), gt_ptr_from_u32((u32) object_ptr->s32_4));
    }
    else
    {
      fn_str_vector_m_fill_insert_50e6_003e2db8(object_ptr, object_ptr->s32_4, stride + (delta * 0x33333333), frame.slot_64);
    }
    GT_STORE_P(frame.slot_64[0] , gen_tbl_004ca6e0);
    FUN_001d2684(frame.slot_64);
    distance = 0;
    delta = 0;
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003f16e4_ptr, value->ptr_c);
    while (1)
    {
      GT_STORE_P(frame.slot_98 , gen_arru8_00570fdc);
      frame.slot_90 = object_ptr->s32_0 + delta;
      frame.slot_94 = 0xffffffff;
      distance = distance + 1;
      GT_STORE_P(frame.slot_9c , gen_tbl_004ca718);
      delta = delta + 0x28;
      GT_LOAD_FN(Vcall_003f16e4_1, GT_LOAD_P(Vtable_003f16e4_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_9c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_9c , gen_tbl_004c9990);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_98) + (-0xc));
      if (aux_ptr != gen_arru32_00570fd0)
      {
        offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_98) + (-4), 0xffffffff);
        if (offset < 1)
        {
          FUN_0038142c(aux_ptr, frame.slot_9f);
        }
      }
      if (stride == distance)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003f16e4_ptr, value->ptr_c);
    }

  }
  return;
}
