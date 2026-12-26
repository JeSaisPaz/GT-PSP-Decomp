/* GT PSP EBOOT 0x0033b098 - leaf helper */
#include "p2r2_b12_00.h"
void *gen_p2r2_b12_00_0033b098(Arg0Object_147498 *value, u32 value2, s32 value3, s32 value4)
{
  s8 *aux_ptr;
  LocalView_p2r2_b12_00_0033b098_tmp *object_ptr;
  s32 offset;
  LocalView_p2r2_b12_00_0033b098_ptr2 *item_ptr;
  (void) value2;
  if (value->s32_24 != 0)
  {
    offset = 0;
    object_ptr = (void *) value;
    if (value->u8_20 == '\0')
    {
      do
      {
        offset = offset + 1;
        if (value->s32_24 == offset)
        {
          return 0;
        }
        aux_ptr = ((void *) object_ptr) + 0x21;
        object_ptr = ((void *) object_ptr) + 1;
      }
      while ((*aux_ptr) == '\0');
      if (offset < 0)
      {
        return 0;
      }
      offset = offset * 4;
    }
    else
    {
      offset = 0;
    }
    item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) value) + offset))));
    if (item_ptr != 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0033b098_tmp, item_ptr->ptr_0);
      while (1)
      {
        if (object_ptr->s32_38 == value3)
        {
          if (object_ptr->s32_3c == value4)
          {
            return object_ptr;
          }
          item_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0033b098_ptr2, item_ptr->ptr_8);
        }
        else
        {
          item_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0033b098_ptr2, item_ptr->ptr_8);
        }
        if (item_ptr == 0)
          break;
        object_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0033b098_tmp, item_ptr->ptr_0);
      }

    }
  }
  return 0;
}
