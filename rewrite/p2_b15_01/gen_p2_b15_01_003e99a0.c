/* GT PSP EBOOT 0x003e99a0 - leaf helper */
#include "p2_b15_01.h"
void gen_p2_b15_01_003e99a0(Arg0Object_e612df *value, Arg1Object_ef60cd *object2)
{
  Frame_003e99a0 frame;
  s32 offset;
  s32 delta;
  LocalView_p2_b15_01_003e99a0_ptr *object_ptr;
  u32 *aux_ptr;
  u32 distance;
  u32 stride;
  stride = value->u32_8;
  if (((s32) stride) < 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003e99a0_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_9c);
    GT_STORE_P(frame.slot_9c[0] , gen_tbl_004c9e00);
    frame.slot_7c = 0;
    frame.slot_78 = 0;
    frame.slot_74 = 0;
    frame.slot_70 = 0;
    offset = object_ptr->s32_4;
    delta = (offset - object_ptr->s32_0) >> 4;
    if (((u32) (delta * (-0x55555555))) < 2)
    {
      fn_str_vector_m_fill_insert_003e2708(object_ptr, offset, (delta * 0x55555555) + 1, frame.slot_9c);
    }
    else
    {
      FUN_003e1a78(object_ptr, object_ptr->s32_0 + 0x30, offset);
    }
    GT_STORE_P(frame.slot_9c[0] , gen_tbl_004c9e00);
    FUN_001d2684(frame.slot_9c);
    frame.slot_a0 = GT_LOAD_P(LocalView_p2_b15_01_003e99a0_ptr, value->ptr_c)->u32_0;
    GT_STORE_P(frame.slot_a8 , gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_ac , gen_tbl_004c9e38);
    frame.slot_a4 = 0xffffffff;
    fn_str_mvectorsection_00171314(&frame.slot_ac, object2);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc));
    GT_STORE_P(frame.slot_ac , gen_tbl_004c9990);
    if ((aux_ptr != gen_arru32_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_a8) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(aux_ptr, &frame.slot_b0);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003e99a0_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_6c);
    GT_STORE_P(frame.slot_6c[0] , gen_tbl_004c9e00);
    frame.slot_4c = 0;
    frame.slot_48 = 0;
    frame.slot_44 = 0;
    frame.slot_40 = 0;
    delta = (object_ptr->s32_4 - object_ptr->s32_0) >> 4;
    if (stride < ((u32) (delta * (-0x55555555))))
    {
      FUN_f4d7_003e1a78(object_ptr, object_ptr->s32_0 + (stride * 0x30), gt_ptr_from_u32((u32) object_ptr->s32_4));
    }
    else
    {
      fn_str_vector_m_fill_insert_50e6_003e2708(object_ptr, object_ptr->s32_4, stride + (delta * 0x55555555), frame.slot_6c);
    }
    GT_STORE_P(frame.slot_6c[0] , gen_tbl_004c9e00);
    FUN_001d2684(frame.slot_6c);
    distance = 0;
    delta = 0;
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003e99a0_ptr, value->ptr_c);
    while (1)
    {
      GT_STORE_P(frame.slot_a8 , gen_arru8_00570fdc);
      frame.slot_a0 = delta + object_ptr->s32_0;
      frame.slot_a4 = 0xffffffff;
      distance = distance + 1;
      GT_STORE_P(frame.slot_ac , gen_tbl_004c9e38);
      delta = delta + 0x30;
      GT_LOAD_FN(Vcall_003e99a0_1, GT_LOAD_P(Vtable_003e99a0_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_ac, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_ac , gen_tbl_004c9990);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc));
      if (aux_ptr != gen_arru32_00570fd0)
      {
        offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_a8) + (-4), 0xffffffff);
        if (offset < 1)
        {
          FUN_0038142c(aux_ptr, frame.slot_af);
        }
      }
      if (stride == distance)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003e99a0_ptr, value->ptr_c);
    }

  }
  return;
}
