/* GT PSP EBOOT 0x002f52e8 - leaf helper */
#include "p2r5_b11_01.h"
void p2r5_p2r5_b11_01_002f52e8(Arg0Object_44164e *value, Arg1Object_4d9e03 *value2, s32 *object3, s32 value4)
{
  u16 state;
  LocalView_p2r5_b11_01_002f52e8_tmp *object_ptr;
  s32 *aux_ptr;
  s32 *temp_ptr;
  s32 offset;
  u32 delta;
  if (object3 != 0)
  {
    if (value4 == 0)
    {
      value4 = 0;
      temp_ptr = object3;
      aux_ptr = object3;
      if ((*object3) != 0)
      {
        do
        {
          aux_ptr = (s32 *) (((u8 *) aux_ptr) + 8);
          temp_ptr = (s32 *) (((u8 *) temp_ptr) + 8);
        }
        while ((*aux_ptr) != 0);
        value4 = ((u8 *) temp_ptr) - ((u8 *) object3);
      }
      value4 = value4 >> 3;
      state = value->u16_1e;
    }
    else
    {
      state = value->u16_1e;
    }
    if (state != 0)
    {
      delta = 0;
      object_ptr = GT_LOAD_P(LocalView_p2r5_b11_01_002f52e8_tmp, value->ptr_58);
      while (1)
      {
        object_ptr = FUN_0043cb9c(object3, value4, *((u32 *) (((void *) object_ptr) + (delta * 8))));
        offset = delta * 4;
        delta = delta + 1;
        if (object_ptr != 0)
        {
          *((u32 *) (((u8 *) GT_LOAD_P(void, value2->voidptr_14)) + offset)) = object_ptr->u32_4;
        }
        if (value->u16_1e <= delta)
          break;
        object_ptr = GT_LOAD_P(LocalView_p2r5_b11_01_002f52e8_tmp, value->ptr_58);
      }

    }
  }
  return;
}
