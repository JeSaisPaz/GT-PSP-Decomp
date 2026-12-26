/* GT PSP EBOOT 0x0040fa68 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_0040fa68(Arg0Object_ddeba3 *value, Arg1Object_24b54a *object2)
{
  Frame_0040fa68 frame;
  u32 offset;
  s32 delta;
  LocalView_p2_b16_00_0040fa68_ptr *object_ptr;
  u32 *aux_ptr;
  u32 distance;
  distance = value->u32_8;
  if (((s32) distance) < 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040fa68_ptr, value->ptr_c);
    FUN_001f609c(frame.slot_6c);
    delta = object_ptr->s32_4;
    distance = (delta - object_ptr->s32_0) >> 4;
    if (distance < 2)
    {
      fn_str_vector_m_fill_insert_1ba5_0040ebdc(object_ptr, delta, 1 - distance, frame.slot_6c);
    }
    else
    {
      FUN_91ce_0040e2c8(object_ptr, object_ptr->s32_0 + 0x10, delta);
    }
    FUN_001f5b74(frame.slot_6c);
    frame.slot_40 = GT_LOAD_P(LocalView_p2_b16_00_0040fa68_ptr, value->ptr_c)->u32_0;
    GT_STORE_P(frame.slot_48 , gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_4c , gen_tbl_004cbcb0);
    frame.slot_44 = 0xffffffff;
    fn_str_color_name_001f75b4(&frame.slot_4c, object2);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));
    GT_STORE_P(frame.slot_4c , gen_tbl_004c9990);
    if ((aux_ptr != gen_arru32_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(aux_ptr, &frame.slot_70);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040fa68_ptr, value->ptr_c);
    FUN_001f609c(frame.slot_5c);
    offset = (object_ptr->s32_4 - object_ptr->s32_0) >> 4;
    if (distance < offset)
    {
      FUN_0040e2c8(object_ptr, object_ptr->s32_0 + (distance * 0x10), object_ptr->s32_4);
    }
    else
    {
      fn_str_vector_m_fill_insert_50e6_0040ebdc(object_ptr, object_ptr->s32_4, distance - offset, frame.slot_5c);
    }
    FUN_001f5b74(frame.slot_5c);
    offset = 0;
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040fa68_ptr, value->ptr_c);
    while (1)
    {
      GT_STORE_P(frame.slot_48 , gen_arru8_00570fdc);
      frame.slot_40 = object_ptr->s32_0 + (offset * 0x10);
      frame.slot_44 = 0xffffffff;
      GT_STORE_P(frame.slot_4c , gen_tbl_004cbcb0);
      offset = offset + 1;
      GT_LOAD_FN(Vcall_0040fa68_1, GT_LOAD_P(Vtable_0040fa68_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_4c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_4c , gen_tbl_004c9990);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));
      if (aux_ptr != gen_arru32_00570fd0)
      {
        delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff);
        if (delta < 1)
        {
          FUN_0038142c(aux_ptr, frame.slot_6f);
        }
      }
      if (distance == offset)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0040fa68_ptr, value->ptr_c);
    }

  }
  return;
}
