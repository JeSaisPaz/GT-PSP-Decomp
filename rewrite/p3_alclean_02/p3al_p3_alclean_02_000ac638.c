/* GT PSP EBOOT 0x000ac638 - leaf helper */
#include "p3_alclean_02.h"
Arg0Object_487b0f *p3al_p3_alclean_02_000ac638(Arg0Object_487b0f *object, void *value2, u32 value3)
{
  Frame_000ac638 frame;
  LocalView_p3_alclean_02_000ac638_tmp *object_ptr;
  s32 offset;
  LocalView_p3_alclean_02_000ac638_tmp3 *item_ptr;
  s32 state;
  FUN_00330888(value2 + 0x20);
  FUN_0038fcd8(frame.slot_2c, value3, frame.slot_2f);
  object_ptr = FUN_003aad18(value2 + 8, frame.slot_2c);
  if ((value2 + 0xc) == object_ptr)
  {
    object->u32_0 = 0;
  }
  else
  {
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_02_000ac638_tmp3, object_ptr->ptr_18);
    if (item_ptr == 0)
    {
      object->u32_0 = 0;
    }
    else
    {
      if (item_ptr->s32_4 != 0)
      {
        GT_STORE_P(object->ptr_4 , (void *) ((void *) item_ptr));
        do
        {
          offset = item_ptr->s32_4;
          if (offset == 0)
            goto label_1;
        }
        while (offset != item_ptr->s32_4);
        item_ptr->s32_4 = offset + 1;
        label_1:
        object->u32_0 = object_ptr->u32_14;

        goto label_2;
      }
      object->u32_0 = 0;
    }
  }
  object->u32_4 = 0;
  label_2:
  if ((((void *) (((LocalView_p3_alclean_02_000ac638_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_02_000ac638_tmp, frame.slot_2c[0]) + (-0xc))))) != gen_arru8_00571298) && ((state = FUN_0035c804(((LocalView_p3_alclean_02_000ac638_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_02_000ac638_tmp, frame.slot_2c[0]) + (-4))), 0xffffffff), state < 1)))
  {
    thunk_FUN_00331254(((LocalView_p3_alclean_02_000ac638_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_02_000ac638_tmp, frame.slot_2c[0]) + (-0xc))), &frame.slot_30);
  }

  FUN_b73d_00330b24(value2 + 0x20);
  return object;
}
