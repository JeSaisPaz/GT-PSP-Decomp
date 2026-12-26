/* GT PSP EBOOT 0x0033b3d0 - leaf helper */
#include "p2r3_b12_00.h"
s32 gen_p2r3_b12_00_0033b3d0(Arg0Object_207c71 *value)
{
  s8 *aux_ptr;
  void *temp_ptr;
  u16 *call_ptr;
  LocalView_p2r3_b12_00_0033b3d0_ptr3 *object_ptr;
  s32 offset;
  u32 delta;
  if ((value->s32_28 != 4) && (value->s32_24 != 0))
  {
    offset = 0;
    temp_ptr = value;
    if (((u8) value->s8_20) == '\0')
    {
      do
      {
        offset = offset + 1;
        if (value->s32_24 == offset)
        {
          return -1;
        }
        aux_ptr = (void *) (((u8 *) temp_ptr) + 0x21);
        temp_ptr = ((u8 *) temp_ptr) + 1;
      }
      while ((*aux_ptr) == '\0');
      if (offset < 0)
      {
        return -1;
      }
      offset = offset * 4;
    }
    else
    {
      offset = 0;
    }
    object_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) value) + offset))));
    delta = 0xffffffff;
    if (object_ptr != 0)
    {
      do
      {
        call_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
        object_ptr = GT_LOAD_P(LocalView_p2r3_b12_00_0033b3d0_ptr3, object_ptr->ptr_8);
        if (((s32) delta) < ((s32) ((u32) (*call_ptr))))
        {
          delta = (u32) (*call_ptr);
        }
      }
      while (object_ptr != 0);
      if ((-1) < ((s32) delta))
      {
        return delta + 1;
      }
    }
  }
  return -1;
}
