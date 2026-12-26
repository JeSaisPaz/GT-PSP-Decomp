/* GT PSP EBOOT 0x002da0e4 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002da0e4(Arg0Object_a0f2ed *object, s32 value2)
{
  s16 state;
  LocalView_p2r9g_b11_00_002da0e4_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002da0e4_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002da0e4_ptr2 *node_ptr;
  if ((object->u8_8f & 1) != 0)
  {
    if (value2 == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da0e4_tmp, object->ptr_90);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da0e4_tmp, object->ptr_90);
      if (GT_LOAD_FN(Vcall_002da0e4_1, object_ptr->ptr_18) != 0)
      {
        GT_LOAD_FN(Vcall_002da0e4_1, object_ptr->ptr_18)(object, 1);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da0e4_tmp, object->ptr_90);
      }
    }
    if (GT_LOAD_FN(Vcall_002da0e4_2, object_ptr->ptr_4) != 0)
    {
      GT_LOAD_FN(Vcall_002da0e4_2, object_ptr->ptr_4)(object, 1);
      state = object->s16_12;
      goto label_1;
    }
  }
  state = object->s16_12;
  label_1:
  if (state < 0)
  {
    state = object->s16_22;
  }
  else
  {
    FUN_002d8230(state);
    state = object->s16_22;
  }

  if ((-1) < state)
  {
    FUN_af41_002d6528(state);
  }
  object->s32_c = 0;
  FUN_002e7808();
  node_ptr = (void *) GT_LOAD_P(Arg0Object_a0f2ed, object->ptr_0);
  if (((void *) node_ptr) != object)
  {
    GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(Arg0Object_a0f2ed, object->ptr_4));
    item_ptr = (void *) GT_LOAD_P(Arg0Object_a0f2ed, object->ptr_4);
    GT_STORE_P(object->ptr_4 , (void *) object);
    GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
    GT_STORE_P(object->ptr_0 , (void *) object);
  }
  object_ptr = GT_LOAD_P(void, gen_ptr_0053c688);
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_0053c688);
  GT_STORE_P(object_ptr->ptr_4 , (void *) object);
  GT_STORE_P(object->ptr_0 , (void *) object_ptr);
  GT_STORE_P(GT_LOAD_P(Arg0Object_a0f2ed, object->ptr_4)->ptr_0 , (void *) object);
  FUN_002e782c();
  return;
}
