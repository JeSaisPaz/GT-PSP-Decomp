/* GT PSP EBOOT 0x003eba18 - leaf helper */
#include "p2_b15_01.h"
void gen_p2_b15_01_003eba18(Arg0Object_16c489 *value, Arg1Object_aa0c18 *object2)
{
  Frame_003eba18 frame;
  u32 offset;
  s32 delta;
  LocalView_p2_b15_01_003eba18_ptr *object_ptr;
  u32 *aux_ptr;
  u32 distance;
  distance = value->u32_8;
  if (((s32) distance) < 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003eba18_ptr, value->ptr_c);
    frame.slot_4c = 0;
    delta = object_ptr->s32_4;
    distance = (delta - object_ptr->s32_0) >> 2;
    if (distance < 2)
    {
      fn_str_vector_m_fill_insert_a45a_003eb324(object_ptr, delta, 1 - distance, &frame.slot_4c);
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2_b15_01_003eba18_ptr, value->ptr_c);
    }
    else
    {
      FUN_003eb1a8(object_ptr, object_ptr->s32_0 + 4, delta);
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2_b15_01_003eba18_ptr, value->ptr_c);
    }
    frame.slot_38 = *aux_ptr;
    GT_STORE_P(frame.slot_40 , gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_44 , gen_tbl_004c99f0);
    frame.slot_3c = 0xffffffff;
    FUN_00184bb8(&frame.slot_44, object2);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_40) + (-0xc));
    GT_STORE_P(frame.slot_44 , gen_tbl_004c9990);
    if ((aux_ptr != gen_arru32_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_40) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(aux_ptr, &frame.slot_50);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003eba18_ptr, value->ptr_c);
    frame.slot_48 = 0;
    offset = (object_ptr->s32_4 - object_ptr->s32_0) >> 2;
    if (distance < offset)
    {
      FUN_f4d7_003eb1a8(object_ptr, object_ptr->s32_0 + (distance * 4), gt_ptr_from_u32((u32) object_ptr->s32_4));
    }
    else
    {
      fn_str_vector_m_fill_insert_19f3_003eb324(object_ptr, object_ptr->s32_4, distance - offset, &frame.slot_48);
    }
    offset = 0;
    object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003eba18_ptr, value->ptr_c);
    while (1)
    {
      GT_STORE_P(frame.slot_40 , gen_arru8_00570fdc);
      frame.slot_38 = object_ptr->s32_0 + (offset * 4);
      frame.slot_3c = 0xffffffff;
      GT_STORE_P(frame.slot_44 , gen_tbl_004c99f0);
      offset = offset + 1;
      GT_LOAD_FN(Vcall_003eba18_1, GT_LOAD_P(Vtable_003eba18_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_44, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_44 , gen_tbl_004c9990);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_40) + (-0xc));
      if (aux_ptr != gen_arru32_00570fd0)
      {
        delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_40) + (-4), 0xffffffff);
        if (delta < 1)
        {
          FUN_0038142c(aux_ptr, frame.slot_4f);
        }
      }
      if (distance == offset)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b15_01_003eba18_ptr, value->ptr_c);
    }

  }
  return;
}
