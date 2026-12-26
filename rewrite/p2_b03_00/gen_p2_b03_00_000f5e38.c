/* GT PSP EBOOT 0x000f5e38 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f5e38(Arg0Object_dacb3d *object, s32 value2)
{
  Frame_000f5e38 frame;
  s16 state;
  s16 *aux_ptr;
  s16 *temp_ptr;
  void *call_ptr;
  LocalView_p2_b03_00_000f5e38_tmp2 *object_ptr;
  s16 *data_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5e38_tmp2, object->ptr_0);
  data_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
  if (data_ptr != GT_LOAD_P(void, object_ptr->voidptr_8))
  {
    state = *data_ptr;
    aux_ptr = (s16 *) (((u8 *) data_ptr) + 4);
    temp_ptr = (s16 *) (((u8 *) data_ptr) + 4);
    while (value2 != state)
    {
      if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_8))
      {
        return;
      }
      state = *temp_ptr;
      data_ptr = aux_ptr;
      aux_ptr = (s16 *) (((u8 *) aux_ptr) + 4);
      temp_ptr = (s16 *) (((u8 *) temp_ptr) + 4);
    }

    FUN_002ffa04(GT_LOAD_P(void, object_ptr->voidptr_1c), value2);
    call_ptr = FUN_003b7c8c((LocalView_p2_b03_00_NestedView_000f5e38_1 *) (((u8 *) GT_LOAD_P(LocalView_p2_b03_00_000f5e38_tmp2, object->ptr_0)) + 4), data_ptr);
    GT_STORE_P(frame.slot_30 , (GenCode ) gen_func_003b7694);
    frame.slot_2c = 0;
    FUN_003b7790(call_ptr, GT_LOAD_P(LocalView_p2_b03_00_000f5e38_tmp2, object->ptr_0)->u32_8, &frame.slot_30);
  }
  return;
}
