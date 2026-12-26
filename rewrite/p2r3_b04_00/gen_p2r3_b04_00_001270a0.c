/* GT PSP EBOOT 0x001270a0 - leaf helper */
#include "p2r3_b04_00.h"
u32 gen_p2r3_b04_00_001270a0(Arg0Object_5e4e02 *object, u32 value2)
{
  s8 state;
  u32 result;
  s32 status;
  s8 *aux_ptr;
  s8 *temp_ptr;
  result = FUN_826d_0031d410(value2, 0x35);
  status = FUN_826d_0031d410(value2, 0x38);
  temp_ptr = GT_LOAD_P(void, object->voidptr_0);
  aux_ptr = GT_LOAD_P(void, object->voidptr_4);
  if (status != 0)
  {
    result = result | 8;
  }
  if (aux_ptr != temp_ptr)
  {
    state = *temp_ptr;
    while (1)
    {
      if (state == '\x06')
      {
        status = FUN_826d_0031d410(value2, 0x36);
        aux_ptr = GT_LOAD_P(void, object->voidptr_4);
        if (status != 0)
        {
          result = result | 2;
        }
      }
      else
        if (state == '\v')
      {
        status = FUN_826d_0031d410(value2, 0x39);
        aux_ptr = GT_LOAD_P(void, object->voidptr_4);
        if (status != 0)
        {
          result = result | 4;
        }
      }
      temp_ptr = (void *) (((u8 *) temp_ptr) + 2);
      if (aux_ptr == temp_ptr)
        break;
      state = *temp_ptr;
    }

  }
  return result;
}
