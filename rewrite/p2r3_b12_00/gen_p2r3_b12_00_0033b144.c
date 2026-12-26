/* GT PSP EBOOT 0x0033b144 - leaf helper */
#include "p2r3_b12_00.h"
void *gen_p2r3_b12_00_0033b144(Arg0Object_baad00 *value, u32 value2)
{
  s8 *aux_ptr;
  s32 offset;
  LocalView_p2r3_b12_00_0033b144_ptr2 *object_ptr;
  void *temp_ptr;
  if (value->s32_24 != 0)
  {
    offset = 0;
    temp_ptr = value;
    if (((u8) value->s8_20) == '\0')
    {
      do
      {
        offset = offset + 1;
        if (offset == value->s32_24)
        {
          return 0;
        }
        aux_ptr = (void *) (((u8 *) temp_ptr) + 0x21);
        temp_ptr = ((u8 *) temp_ptr) + 1;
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
    object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) value) + offset))));
    if (object_ptr != 0)
    {
      temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
      while (1)
      {
        offset = FUN_0033b9e0((void *) (((u8 *) temp_ptr) + 0x12), value2);
        if (offset != 0)
        {
          return temp_ptr;
        }
        object_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_0033b144_ptr2, object_ptr->ptr_8);
        if (object_ptr == 0)
          break;
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
      }

    }
  }
  return 0;
}
