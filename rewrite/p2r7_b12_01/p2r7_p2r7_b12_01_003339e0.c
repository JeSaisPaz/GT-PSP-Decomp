/* GT PSP EBOOT 0x003339e0 - leaf helper */
#include "p2r7_b12_01.h"
void p2r7_p2r7_b12_01_003339e0(Arg0Object_58de69 *value)
{
  s32 offset;
  s32 delta;
  LocalView_p2r7_b12_01_003339e0_ptr *object_ptr;
  void *cursor;
  LocalView_p2r7_b12_01_003339e0_ptr2 *item_ptr;
  LocalView_p2r7_b12_01_003339e0_ptr3 *node_ptr;
  s32 distance;
  delta = value->s32_8;
  if (delta < 1)
  {
    cursor = GT_LOAD_P(void, value->voidptr_4);
  }
  else
  {
    cursor = GT_LOAD_P(void, value->voidptr_4);
    distance = 0;
    offset = 0;
    do
    {
      item_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (offset + cursor))));
      if (item_ptr != 0)
      {
        object_ptr = GT_LOAD_P(LocalView_p2r7_b12_01_003339e0_ptr, item_ptr->ptr_4);
        while (1)
        {
          GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004d68f8);
          node_ptr = GT_LOAD_P(LocalView_p2r7_b12_01_003339e0_ptr3, item_ptr->ptr_c);
          if ((object_ptr != 0) && ((delta = object_ptr->s32_4, object_ptr->s32_4 = delta + (-1), (delta + (-1)) == 0)))
          {
            GT_LOAD_FN(Vcall_003339e0_1, GT_LOAD_P(Vtable_003339e0_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
          }
          FUN_00360654(item_ptr);
          if (node_ptr == 0)
            break;
          object_ptr = GT_LOAD_P(LocalView_p2r7_b12_01_003339e0_ptr, node_ptr->ptr_4);
          item_ptr = (void *) node_ptr;
        }

        delta = value->s32_8;
        cursor = GT_LOAD_P(void, value->voidptr_4);
      }
      distance = distance + 1;
      offset = distance * 8;
    }
    while (distance < delta);
  }
  if (cursor == 0)
  {
    value->u32_c = 0;
  }
  else
  {
    thunk_FUN_af41_0035dfc0(gt_u32_from_ptr(cursor));
    value->u32_c = 0;
  }
  value->u32_4 = 0;
  value->u32_8 = 0;
  return;
}
