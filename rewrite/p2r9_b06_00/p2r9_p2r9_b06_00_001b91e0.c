/* GT PSP EBOOT 0x001b91e0 - leaf helper */
#include "p2r9_b06_00.h"
void p2r9_p2r9_b06_00_001b91e0(Arg0Object_6c88c5 *object, Arg1Object_bbf90f *value2)
{
  Frame_001b91e0 frame;
  u32 word;
  u32 value;
  u32 result;
  u32 data_word;
  LocalView_p2r9_b06_00_001b91e0_tmp5 *object_ptr;
  FnPtr_001b91e0_ptr field_value;
  LocalView_p2r9_b06_00_001b91e0_ptr2 *item_ptr;
  FUN_002763d4(object, value2);
  if (value2 != 0)
  {
    field_value = GT_LOAD_FN(FnPtr_001b91e0_ptr, GT_LOAD_P(Vtable_001b91e0_object, object->ptr_0)->ptr_108);
    result = FUN_00277db0(value2);
    FUN_d690_00381eb8(frame.slot_2c, result, frame.slot_2f);
    (*field_value)(object, frame.slot_2c);
    if (((void *) (((LocalView_p2r9_b06_00_001b91e0_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b91e0_tmp5, frame.slot_2c[0]) + (-0xc))))) == gen_arru8_00570fd0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b91e0_tmp5, value2->ptr_3c);
    }
    else
    {
      if (gt_gen_xadd_0035c804(((LocalView_p2r9_b06_00_001b91e0_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b91e0_tmp5, frame.slot_2c[0]) + (-4))), 0xffffffff) < 1)
      {
        FUN_0038142c(((LocalView_p2r9_b06_00_001b91e0_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b91e0_tmp5, frame.slot_2c[0]) + (-0xc))), &frame.slot_30);
        object_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b91e0_tmp5, value2->ptr_3c);
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b91e0_tmp5, value2->ptr_3c);
      }
    }
    item_ptr = ((void *) object) + 0x3c;
    if ((object_ptr == 0) || (object_ptr->s32_4 == 0))
    {
      object_ptr = 0;
    }
    else
    {
      FUN_fix706bc5_00257a08(GT_LOAD_P(LocalView_p2r9_b06_00_001b91e0_tmp5, value2->ptr_3c));
    }
    if (item_ptr->s32_0 == 0)
    {
      GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) object_ptr));
    }
    else
    {
      FUN_00257930(((u32 *) object)[15]);
      GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) object_ptr));
    }
    if (object->s32_40 == 0)
    {
      object->s32_40 = 0;
    }
    else
    {
      FUN_00257930(((u32 *) object)[16]);
      object->s32_40 = 0;
    }
    object->s32_4c = 0;
    FUN_6c6e_0026623c(((void *) object) + 0x58, ((void *) value2) + 0x58);
    data_word = object->s32_60;
    word = value2->u32_60 & 4;
    object->s32_60 = (data_word & 0xfffffffb) | word;
    value = value2->u32_60 & 8;
    object->s32_60 = ((data_word & 0xfffffe63) | word) | value;
    object->s32_60 = (((data_word & 0xfffffc63) | word) | value) | (value2->u32_60 & 0x200);
  }
  return;
}
