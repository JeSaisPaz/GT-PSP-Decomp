/* GT PSP EBOOT 0x00327db8 - leaf helper */
#include "p2r5_b12_00.h"
LocalView_p2r5_b12_00_00327db8_ptr2 *p2r5_p2r5_b12_00_00327db8(Arg0Object_5ea975 *value, u32 value2)
{
  u32 offset;
  u32 *aux_ptr;
  LocalView_p2r5_b12_00_00327db8_ptr2 *object_ptr;
  LocalView_p2r5_b12_00_00327db8_ptr2 *item_ptr;
  LocalView_p2r5_b12_00_00327db8_ptr4 *node_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r5_b12_00_00327db8_ptr2, value->ptr_38);
  if (object_ptr == 0)
  {
    return 0;
  }
  offset = object_ptr->u32_0;
  aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
  item_ptr = object_ptr;
  node_ptr = 0;
  if (offset < value2)
  {
    while (1)
    {
      item_ptr = (void *) aux_ptr;
      if (item_ptr == 0)
      {
        return 0;
      }
      offset = item_ptr->u32_0;
      aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
      if (value2 <= offset)
        break;
      object_ptr = item_ptr;
    }

    node_ptr = (void *) object_ptr;
  }
  object_ptr = (void *) aux_ptr;
  if ((value2 + 8) <= offset)
  {
    object_ptr = (LocalView_p2r5_b12_00_00327db8_ptr2 *) ((((u8 *) item_ptr) + (value2 & 0xfffffffc)) + 4);
    GT_STORE_P(object_ptr->ptr_4 , aux_ptr);
    item_ptr->u32_0 = value2;
    object_ptr->u32_0 = (offset - value2) - 4;
  }
  if (node_ptr == 0)
  {
    GT_STORE_P(value->ptr_38 , object_ptr);
    return item_ptr;
  }
  GT_STORE_P(node_ptr->ptr_4 , object_ptr);
  return item_ptr;
}
