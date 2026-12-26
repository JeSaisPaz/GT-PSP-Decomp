/* GT PSP EBOOT 0x00328504 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_00328504(Arg0Object_bd9d60 *value, Arg1Object_465279 *value2)
{
  s32 state;
  LocalView_p2r8_b12_00_00328504_tmp2 *object_ptr;
  LocalView_p2r8_b12_00_00328504_tmp3 *item_ptr;
  s32 offset;
  s32 status;
  LocalView_p2r8_b12_00_00328504_tmp6 *node_ptr;
  LocalView_p2r8_b12_00_00328504_tmp7 *record_ptr;
  s32 mode;
  mode = ((u8 *) GT_LOAD_P(void, value2->voidptr_4)) - ((u8 *) value2);
  state = FUN_003284a4(value, mode);
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) value) + (state * 4))) + 0x10)));
  if (object_ptr == 0)
  {
    node_ptr = 0;
  }
  else
  {
    status = GT_LOAD_P(u8, object_ptr->ptr_4) - ((u8 *) object_ptr);
    node_ptr = 0;
    item_ptr = (void *) object_ptr;
    if (status <= mode)
    {
      while (1)
      {
        object_ptr = (void *) item_ptr;
        if ((mode == status) && (((s32) (__INTPTR_TYPE__) (((void *) value2))) < ((s32) (__INTPTR_TYPE__) (((void *) object_ptr)))))
        {
          if (node_ptr == 0)
            goto label_1;
          GT_STORE_P(node_ptr->ptr_c , value2);
          item_ptr = (void *) object_ptr;
          goto label_2;
        }
        item_ptr = (void *) GT_LOAD_P(Arg1Object_465279, object_ptr->ptr_c);
        node_ptr = (void *) object_ptr;
        if (item_ptr == 0)
        {
          GT_STORE_P(object_ptr->ptr_c , value2);
          goto label_2;
        }
        status = GT_LOAD_P(u8, item_ptr->ptr_4) - ((u8 *) item_ptr);
        if (mode < status)
          break;
      }

      GT_STORE_P(object_ptr->ptr_c , value2);
      goto label_2;
    }
  }
  label_1:
  GT_STORE_P(*((GT_PTR32(void) *) (((u8 *) (((void *) value) + (state * 4))) + 0x10)), (void *) value2);

  item_ptr = (void *) object_ptr;
  label_2:
  GT_STORE_P(value2->ptr_8 , node_ptr);

  GT_STORE_P(value2->ptr_c , item_ptr);
  if (item_ptr == 0)
  {
    offset = 0xf;
    status = value->s32_4c;
    record_ptr = (void *) value;
    while (status == 0)
    {
      offset = offset + (-1);
      if (offset == (-1))
      {
        return;
      }
      status = record_ptr->s32_48;
      record_ptr = ((void *) record_ptr) + (-4);
    }

    if (state == offset)
    {
      GT_STORE_P(value->ptr_50 , value2);
    }
  }
  else
  {
    GT_STORE_P(item_ptr->ptr_8 , value2);
  }
  return;
}
