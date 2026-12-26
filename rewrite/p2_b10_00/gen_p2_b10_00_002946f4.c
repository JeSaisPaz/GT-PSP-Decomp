/* GT PSP EBOOT 0x002946f4 - leaf helper */
#include "p2_b10_00.h"
s32 gen_p2_b10_00_002946f4(Arg0Object_74946c *value, u32 value2, u32 value3, u32 value4, s32 value5, s32 value6)
{
  u32 state;
  LocalView_p2_b10_00_002946f4_ptr *object_ptr;
  s32 offset;
  s64 status;
  (void) value2;
  if (value6 != value5)
  {
    do
    {
      offset = value5 + ((value6 - value5) / 2);
      object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(LocalView_p2_b10_00_002946f4_ptr, value->ptr_14)) + (offset * 4)))));
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ae328);
      }
      status = GT_LOAD_FN(Vcall_002946f4_1, GT_LOAD_P(Vtable_002946f4_ptr, object_ptr->ptr_0)->ptr_50)(object_ptr);
      state = (u32) (((u64) status) >> 0x20);
      if (status == ((((u64) value4) << 32) | ((u32) value3)))
      {
        return offset;
      }
      if (value4 < state)
      {
        value6 = offset;
      }
      else
        if ((value4 == state) && (value3 < ((u32) status)))
      {
        value6 = offset;
      }
      else
      {
        value5 = offset + 1;
      }
    }
    while (value6 != value5);
  }
  return -1;
}
