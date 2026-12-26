/* GT PSP EBOOT 0x003356d4 - leaf helper */
#include "p2_b12_01.h"
Arg0Object_6d30bb *gen_p2_b12_01_003356d4(Arg0Object_6d30bb *object, u32 value2, Arg2Object_fe81db *object3)
{
  Frame_003356d4 frame;
  LocalView_p2_b12_01_003356d4_tmp *object_ptr;
  LocalView_p2_b12_01_003356d4_ptr *item_ptr;
  FUN_003361c4(object, value2, object3);
  if ((GT_LOAD_P(LocalView_p2_b12_01_003356d4_tmp, object->ptr_4) != 0) && (object3->s32_0 == 1))
  {
    object_ptr = FUN_00335148(value2);
    GT_STORE_P(object3->ptr_0 , (void *) object_ptr);
    gen_p2_b12_01_003356d4((void *) frame.slot_28, value2, object3);
    if (frame.slot_24 != 0)
    {
      object_ptr = FUN_0035e344(0x24);
      FUN_00334c78(object_ptr, 2, object, frame.slot_28);
      if (object_ptr != 0)
      {
        object_ptr->s32_4 = object_ptr->s32_4 + 1;
      }
      GT_STORE_P(frame.slot_30 , gen_tbl_004d6908);
      GT_STORE_P(frame.slot_2c , object_ptr);
      if (((void *) object) != (&frame.slot_30))
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2_b12_01_003356d4_tmp, object->ptr_4);
        if ((item_ptr != 0) && ((object_ptr = GT_LOAD_P(LocalView_p2_b12_01_003356d4_tmp, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1)), (((void *) object_ptr) + (-1)) == 0)))
        {
          GT_LOAD_FN(Vcall_003356d4_1, GT_LOAD_P(Vtable_003356d4_ptr, item_ptr->ptr_0)->ptr_4)(item_ptr);
        }
        GT_STORE_P(object->ptr_4 , GT_LOAD_P(LocalView_p2_b12_01_003356d4_tmp, frame.slot_2c));
        if (GT_LOAD_P(LocalView_p2_b12_01_003356d4_tmp, frame.slot_2c) != 0)
        {
          GT_LOAD_P(LocalView_p2_b12_01_003356d4_tmp, frame.slot_2c)->s32_4 = GT_LOAD_P(LocalView_p2_b12_01_003356d4_tmp, frame.slot_2c)->s32_4 + 1;
        }
      }
      FUN_0044cccc(&frame.slot_30, 0, 0, 0.0f);
    }
    FUN_0044cccc(frame.slot_28, 0, 0, 0.0f);
  }
  return object;
}
