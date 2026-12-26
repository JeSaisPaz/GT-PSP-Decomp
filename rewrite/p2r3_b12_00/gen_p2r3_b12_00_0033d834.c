/* GT PSP EBOOT 0x0033d834 - leaf helper */
#include "p2r3_b12_00.h"
void gen_p2r3_b12_00_0033d834(Arg0Object_f9f739 *value, Arg1Object_9d3597 *value2, u32 value3, Arg3Object_deb61d *value4, u32 value5)
{
  s8 *aux_ptr;
  u32 result;
  LocalView_p2r3_b12_00_0033d834_ptr2 *object_ptr;
  void *temp_ptr;
  LocalView_p2r3_b12_00_0033d834_tmp3 *item_ptr;
  LocalView_p2r3_b12_00_0033d834_tmp4 *node_ptr;
  s32 offset;
  (void) value3;
  if ((0x17 < value5) && (value4->s32_c == (value5 - 0x18)))
  {
    result = thunk_FUN_00343b48(value2->u32_10, 0x18);
    item_ptr = ((void *) value) + 0x454;
    if (value->s32_8d4 != 0)
    {
      offset = 0;
      temp_ptr = item_ptr;
      node_ptr = (void *) item_ptr;
      do
      {
        aux_ptr = (void *) (((u8 *) temp_ptr) + 0x400);
        temp_ptr = ((u8 *) temp_ptr) + 1;
        if (((*aux_ptr) != '\0') && (((u32) value4->u16_8) == node_ptr->u32_200))
        {
          if (offset < 0)
          {
            return;
          }
          object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) item_ptr) + (offset * 4)))));
          if (object_ptr == 0)
          {
            return;
          }
          item_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_0033d834_tmp3, object_ptr->ptr_0);
          if (item_ptr == 0)
          {
            return;
          }
          if (item_ptr->s8_15 == '\0')
          {
            temp_ptr = GT_LOAD_P(void, value4->voidptr_14);
          }
          else
          {
            temp_ptr = GT_LOAD_P(void, value4->voidptr_14);
            if (((s32) (__INTPTR_TYPE__) (temp_ptr)) <= ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, item_ptr->voidptr_1c))))
            {
              if (GT_LOAD_P(void, item_ptr->voidptr_1c) != temp_ptr)
              {
                return;
              }
              if (value4->u32_10 <= item_ptr->u32_18)
              {
                return;
              }
            }
          }
          FUN_0033a670(item_ptr, result, value4->u32_10, temp_ptr);
          return;
        }
        offset = offset + 1;
        node_ptr = ((void *) node_ptr) + 4;
      }
      while (value->s32_8d4 != offset);
    }
  }
  return;
}
