/* GT PSP EBOOT 0x00374180 - leaf helper */
#include "p2_b13_01.h"
u8 *gen_p2_b13_01_00374180(u8 *object, s32 value2, Arg2Object_44477d *object3)
{
  void *aux_ptr;
  u8 *cursor;
  u32 offset;
  s32 index;
  u32 delta;
  u8 *temp_ptr;
  u8 *scan_ptr;
  if (value2 < 2)
  {
    return 0;
  }
  delta = value2 - 1;
  scan_ptr = object;
  do
  {
    offset = object3->s32_4;
    if (offset == 0)
    {
      aux_ptr = FUN_003770cc(object3);
      if (aux_ptr != 0)
      {
        if (object == scan_ptr)
        {
          return 0;
        }
        break;
      }
      aux_ptr = GT_LOAD_P(void, object3->voidptr_0);
      offset = object3->s32_4;
      if (delta < ((u32) object3->s32_4))
      {
        offset = delta;
      }
      cursor = FUN_b62f_00375998(aux_ptr, 10, offset);
    }
    else
    {
      aux_ptr = GT_LOAD_P(void, object3->voidptr_0);
      if (delta < offset)
      {
        offset = delta;
      }
      cursor = FUN_b62f_00375998(aux_ptr, 10, offset);
    }
    if (cursor != 0)
    {
      index = (cursor + 1) - ((u8 *) aux_ptr);
      GT_STORE_P(object3->ptr_0 , cursor + 1);
      object3->s32_4 = object3->s32_4 - index;
      FUN_33d3_00375a88(scan_ptr, aux_ptr, index);
      scan_ptr[index] = 0;
      return object;
    }
    temp_ptr = scan_ptr + (s32) offset;
    GT_STORE_P(object3->ptr_0 , GT_LOAD_P(void, object3->voidptr_0) + offset);
    object3->s32_4 = object3->s32_4 - offset;
    FUN_33d3_00375a88(scan_ptr, aux_ptr, offset);
    delta = delta - offset;
    scan_ptr = temp_ptr;
  }
  while (delta != 0);
  *scan_ptr = 0;
  return object;
}
