/* GT PSP EBOOT 0x0025dc58 - leaf helper */
#include "p2r7_b09_00.h"
void p2r7_p2r7_b09_00_0025dc58(Arg0Object_840318 *value, Arg1Object_30064f *value2)
{
  Frame_0025dc58 frame;
  void *cursor;
  LocalView_p2r7_b09_00_0025dc58_ptr *object_ptr;
  u8 *scan_ptr;
  void *aux_ptr;
  void *temp_ptr;
  frame.slot_3c = value->u32_34;
  frame.slot_38 = value->u32_3c;
  object_ptr = GT_LOAD_P(LocalView_p2r7_b09_00_0025dc58_ptr, value2->ptr_4);
  frame.slot_40 = value->u32_18;
  if (object_ptr == GT_LOAD_P(void, value2->voidptr_8))
  {
    fn_str_vector_m_insert_aux_0041bc90(value2, object_ptr, &frame.slot_40);
  }
  else
  {
    if (object_ptr == 0)
    {
      scan_ptr = 0;
    }
    else
    {
      object_ptr->u32_8 = frame.slot_38;
      object_ptr->u32_0 = frame.slot_40;
      object_ptr->u32_4 = frame.slot_3c;
      scan_ptr = (void *) GT_LOAD_P(LocalView_p2r7_b09_00_0025dc58_ptr, value2->ptr_4);
    }
    GT_STORE_P(value2->ptr_4 , (void *) (scan_ptr + 0xc));
  }
  temp_ptr = GT_LOAD_P(void, value->voidptr_24);
  scan_ptr = GT_LOAD_P(void, value->voidptr_28);
  while (scan_ptr != temp_ptr)
  {
    frame.slot_34 = 0;
    aux_ptr = scan_ptr + (-4);
    frame.slot_30 = 0;
    frame.slot_2c = 0;
    cursor = (void *) GT_LOAD_FN(Vcall_0025dc58_1, GT_LOAD_P(Vtable_0025dc58_obj1, ((LocalView_p2r7_b09_00_0025dc58_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (scan_ptr + (-4))))))->ptr_0)->ptr_14)(GT_LOAD_P(s32, *((GT_PTR32(s32) *) (scan_ptr + (-4)))), &frame.slot_34);
    scan_ptr = aux_ptr;
    if (cursor != 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2r7_b09_00_0025dc58_ptr, value2->ptr_4);
      if (object_ptr == GT_LOAD_P(void, value2->voidptr_8))
      {
        fn_str_vector_m_insert_aux_0041bc90(value2, object_ptr, &frame.slot_34);
      }
      else
      {
        cursor = 0;
        if (object_ptr != 0)
        {
          object_ptr->u32_4 = frame.slot_30;
          object_ptr->u32_0 = frame.slot_34;
          object_ptr->u32_8 = frame.slot_2c;
          cursor = GT_LOAD_P(LocalView_p2r7_b09_00_0025dc58_ptr, value2->ptr_4);
        }
        GT_STORE_P(value2->ptr_4 , cursor + 0xc);
      }
    }
  }

  return;
}
