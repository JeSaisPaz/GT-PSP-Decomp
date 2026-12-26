/* GT PSP EBOOT 0x003add9c - leaf helper */
#include "p2r5_b14_01.h"
Arg0Object_28916f *p2r5_p2r5_b14_01_003add9c(Arg0Object_28916f *object, s32 *object2, void *value3)
{
  u8 *object2_bytes = (u8 *) object2;
  LocalView_p2r5_b14_01_003add9c_tmp2 *object_ptr;
  LocalView_p2r5_b14_01_003add9c_tmp2 *item_ptr;
  LocalView_p2r5_b14_01_003add9c_ptr *node_ptr;
  LocalView_p2r5_b14_01_003add9c_ptr *record_ptr;
  LocalView_p2r5_b14_01_003add9c_ptr *owner_ptr;
  s32 offset;
  s32 *aux_ptr;
  s32 *temp_ptr;
  s32 *call_ptr;
  s32 state;
  s32 status;
  state = object2_bytes - ((u8 *) object);
  if (0 < (state >> 4))
  {
    owner_ptr = ((void *) object) + 0xc;
    record_ptr = ((void *) object) + 8;
    node_ptr = ((void *) object) + 4;
    offset = 0;
    item_ptr = GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, object->ptr_0);
    while (1)
    {
      offset = offset + 1;
      aux_ptr = ((void *) object) + 4;
      temp_ptr = ((void *) object) + 8;
      status = FUN_000b1d6c(GT_LOAD_P(s16, item_ptr->ptr_c), value3);
      call_ptr = ((void *) object) + 0xc;
      if (status != 0)
      {
        return object;
      }
      item_ptr = GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, node_ptr->ptr_0);
      object = (Arg0Object_28916f *) (((u8 *) object) + 16);
      node_ptr = (LocalView_p2r5_b14_01_003add9c_ptr *) (((u8 *) node_ptr) + 16);
      status = FUN_000b1d6c(GT_LOAD_P(s16, item_ptr->ptr_c), value3);
      if (status != 0)
      {
        return (void *) aux_ptr;
      }
      item_ptr = GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, record_ptr->ptr_0);
      record_ptr = (LocalView_p2r5_b14_01_003add9c_ptr *) (((u8 *) record_ptr) + 16);
      status = FUN_000b1d6c(GT_LOAD_P(s16, item_ptr->ptr_c), value3);
      if (status != 0)
      {
        return (void *) temp_ptr;
      }
      item_ptr = GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, owner_ptr->ptr_0);
      owner_ptr = (LocalView_p2r5_b14_01_003add9c_ptr *) (((u8 *) owner_ptr) + 16);
      status = FUN_000b1d6c(GT_LOAD_P(s16, item_ptr->ptr_c), value3);
      if (status != 0)
      {
        return (void *) call_ptr;
      }
      if ((state >> 4) == offset)
        break;
      item_ptr = GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, object->ptr_0);
    }

    state = object2_bytes - ((u8 *) object);
  }
  state = state >> 2;
  if (state != 2)
  {
    if (state != 3)
    {
      if (state != 1)
      {
        return (void *) object2;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, object->ptr_0);
      goto label_1;
    }
    state = FUN_75bc_000b1d6c(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, object->ptr_0)->voidptr_c), value3);
    if (state != 0)
    {
      return object;
    }
    object = (Arg0Object_28916f *) (((u8 *) object) + 4);
  }
  state = FUN_75bc_000b1d6c(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, object->ptr_0)->voidptr_c), value3);
  if (state != 0)
  {
    return object;
  }
  object = (Arg0Object_28916f *) (((u8 *) object) + 4);
  object_ptr = GT_LOAD_P(LocalView_p2r5_b14_01_003add9c_tmp2, object->ptr_0);
  label_1:
  state = FUN_000b1d6c(GT_LOAD_P(s16, object_ptr->ptr_c), value3);

  if (state == 0)
  {
    return (void *) object2;
  }
  return object;
}
