/* GT PSP EBOOT 0x002df4a8 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002df4a8(Arg0Object_b9f1c6 *object)
{
  s16 state;
  LocalView_p2r9s_b11_00_002df4a8_ptr2 *object_ptr;
  LocalView_p2r9s_b11_00_002df4a8_ptr *item_ptr;
  LocalView_p2r9s_b11_00_002df4a8_ptr2 *node_ptr;
  if (gen_data_0053c974 == 0)
  {
    if (((s16) object->s32_1c) < 0)
    {
      state = object->s16_1a;
    }
    else
    {
      FUN_002d6528((s16) object->s32_1c);
      state = object->s16_1a;
    }
    if (state < 0)
    {
      state = (s16) object->s32_18;
    }
    else
    {
      FUN_002e2b34(state);
      state = (s16) object->s32_18;
    }
    if (state < 0)
    {
      node_ptr = (void *) GT_LOAD_P(Arg0Object_b9f1c6, object->ptr_0);
    }
    else
    {
      FUN_af41_002d8230(state);
      node_ptr = (void *) GT_LOAD_P(Arg0Object_b9f1c6, object->ptr_0);
    }
    object->s32_c = 0;
    if (((void *) node_ptr) != object)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(Arg0Object_b9f1c6, object->ptr_4));
      item_ptr = (void *) GT_LOAD_P(Arg0Object_b9f1c6, object->ptr_4);
      GT_STORE_P(object->ptr_4 , (void *) object);
      GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
      GT_STORE_P(object->ptr_0 , (void *) object);
    }
    object_ptr = GT_LOAD_P(void, gen_ptr_0053c95c);
    GT_STORE_P(object->ptr_4 , (void *) gen_arru8_0053c95c);
    GT_STORE_P(object_ptr->ptr_4 , (void *) object);
    GT_STORE_P(object->ptr_0 , (void *) object_ptr);
    GT_STORE_P(GT_LOAD_P(Arg0Object_b9f1c6, object->ptr_4)->ptr_0 , (void *) object);
  }
  else
  {
    object->u8_55 = 1;
  }
  return;
}
