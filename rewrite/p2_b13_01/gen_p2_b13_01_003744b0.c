/* GT PSP EBOOT 0x003744b0 - leaf helper */
#include "p2_b13_01.h"
LocalView_p2_b13_01_003744b0_ptr2 *gen_p2_b13_01_003744b0(u32 *object)
{
  u8 *gen_ptr_004dce60_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_004dce60);
  s16 state;
  s32 offset;
  s16 *aux_ptr;
  LocalView_p2_b13_01_003744b0_ptr2 *object_ptr;
  LocalView_p2_b13_01_003744b0_ptr3 *item_ptr;
  if ((*((s32 *) (gen_ptr_004dce60_bytes + 0x38))) == 0)
  {
    FUN_00374430(GT_LOAD_P(void, gen_ptr_004dce60));
  }
  item_ptr = (void *) (gen_ptr_004dce60_bytes + 0x25c);
  do
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b13_01_003744b0_ptr2, item_ptr->ptr_8);
    if ((-1) < ((s32) (item_ptr->u32_4 + (-1))))
    {
      offset = 0;
      if (object_ptr->s16_c == 0)
      {
        label_1:
        object_ptr->u16_c = 1;

        object_ptr->u16_e = 0xffff;
        object_ptr->u32_0 = 0;
        object_ptr->u32_8 = 0;
        object_ptr->u32_4 = 0;
        object_ptr->u32_10 = 0;
        object_ptr->u32_14 = 0;
        object_ptr->u32_18 = 0;
        object_ptr->u32_30 = 0;
        object_ptr->u32_34 = 0;
        object_ptr->u32_44 = 0;
        object_ptr->u32_48 = 0;
        return object_ptr;
      }
      aux_ptr = ((void *) object_ptr) + 0x68;
      while (object_ptr = ((void *) object_ptr) + 0x5c, offset != (item_ptr->u32_4 + (-1)))
      {
        state = *aux_ptr;
        offset = offset + 1;
        aux_ptr = (s16 *) (((u8 *) aux_ptr) + 92);
        if (state == 0)
          goto label_1;
      }

    }
    object_ptr = GT_LOAD_P(LocalView_p2_b13_01_003744b0_ptr2, item_ptr->ptr_0);
    if (object_ptr == 0)
    {
      object_ptr = FUN_003743b8(object, 4);
      GT_STORE_P(item_ptr->ptr_0 , object_ptr);
      if (object_ptr == 0)
      {
        *object = 0xc;
        return 0;
      }
    }
    item_ptr = (void *) object_ptr;
  }
  while (1);
}
