/* GT PSP EBOOT 0x0040dd08 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_0040dd08(Arg0Object_b6819b *value, Arg1Object_c4fc32 *object2)
{
  Frame_0040dd08 frame;
  s32 offset;
  s32 delta;
  LocalView_p2_b16_00_0040dd08_ptr *object_ptr;
  u32 *aux_ptr;
  u32 distance;
  u32 stride;
  stride = value->u32_8;
  if (((s32) stride) < 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040dd08_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_f0);
    GT_STORE_P(frame.slot_f0[0] , gen_tbl_004cbf88);
    frame.slot_a0 = 0xffffffff;
    frame.slot_c0 = 0xffffffff;
    frame.slot_b0 = 0x3f800000;
    frame.slot_c4 = 0x3f800000;
    frame.slot_c8 = 0x3f800000;
    frame.slot_cc = 0x3f800000;
    frame.slot_d0 = 0x3f800000;
    frame.slot_a4 = 0x3f800000;
    frame.slot_a8 = 0x3f800000;
    frame.slot_ac = 0x3f800000;
    offset = object_ptr->s32_4;
    delta = (offset - object_ptr->s32_0) >> 5;
    if (((u32) (delta * (-0x55555555))) < 2)
    {
      fn_str_vector_m_fill_insert_003e3dcc(object_ptr, offset, (delta * 0x55555555) + 1, frame.slot_f0);
    }
    else
    {
      FUN_003e2244(object_ptr, object_ptr->s32_0 + 0x60, offset);
    }
    GT_STORE_P(frame.slot_f0[0] , gen_tbl_004cbf88);
    FUN_001d2684(frame.slot_f0);
    frame.slot_100 = GT_LOAD_P(LocalView_p2_b16_00_0040dd08_ptr, value->ptr_c)->u32_0;
    GT_STORE_P(frame.slot_108 , gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_10c , gen_tbl_004cbfc0);
    frame.slot_104 = 0xffffffff;
    fn_str_mcolorsection_00201d3c(&frame.slot_10c, object2);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_108) + (-0xc));
    GT_STORE_P(frame.slot_10c , gen_tbl_004c9990);
    if ((aux_ptr != gen_arru32_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_108) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(aux_ptr, &frame.slot_110);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040dd08_ptr, value->ptr_c);
    FUN_001d36a8(frame.slot_90);
    GT_STORE_P(frame.slot_90[0] , gen_tbl_004cbf88);
    frame.slot_40 = 0xffffffff;
    frame.slot_60 = 0xffffffff;
    frame.slot_50 = 0x3f800000;
    frame.slot_64 = 0x3f800000;
    frame.slot_68 = 0x3f800000;
    frame.slot_6c = 0x3f800000;
    frame.slot_70 = 0x3f800000;
    frame.slot_44 = 0x3f800000;
    frame.slot_48 = 0x3f800000;
    frame.slot_4c = 0x3f800000;
    delta = (object_ptr->s32_4 - object_ptr->s32_0) >> 5;
    if (stride < ((u32) (delta * (-0x55555555))))
    {
      FUN_f4d7_003e2244(object_ptr, object_ptr->s32_0 + (stride * 0x60), object_ptr->s32_4);
    }
    else
    {
      fn_str_vector_m_fill_insert_50e6_003e3dcc(object_ptr, object_ptr->s32_4, stride + (delta * 0x55555555), frame.slot_90);
    }
    GT_STORE_P(frame.slot_90[0] , gen_tbl_004cbf88);
    FUN_001d2684(frame.slot_90);
    distance = 0;
    delta = 0;
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040dd08_ptr, value->ptr_c);
    while (1)
    {
      GT_STORE_P(frame.slot_108 , gen_arru8_00570fdc);
      frame.slot_100 = object_ptr->s32_0 + delta;
      frame.slot_104 = 0xffffffff;
      distance = distance + 1;
      GT_STORE_P(frame.slot_10c , gen_tbl_004cbfc0);
      delta = delta + 0x60;
      GT_LOAD_FN(Vcall_0040dd08_1, GT_LOAD_P(Vtable_0040dd08_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_10c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_10c , gen_tbl_004c9990);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_108) + (-0xc));
      if (aux_ptr != gen_arru32_00570fd0)
      {
        offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_108) + (-4), 0xffffffff);
        if (offset < 1)
        {
          FUN_0038142c(aux_ptr, frame.slot_10f);
        }
      }
      if (stride == distance)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040dd08_ptr, value->ptr_c);
    }

  }
  return;
}
