/* GT PSP EBOOT 0x000f4e10 - leaf helper */
#include "p2r5_b03_00.h"
s32 p2r5_p2r5_b03_00_000f4e10(void *value)
{
  u8 word;
  s32 state;
  LocalView_p2r5_b03_00_000f4e10_ptr *object_ptr;
  u32 offset;
  s32 status;
  word = 0;
  status = 0x7fffffff;
  offset = 0;
  state = 0;
  do
  {
    if (((((s32) offset) < 0) || ((((*((s32 *) (((state * 4) + value) + 0x2c))) >> (offset & 0x1f)) & 1U) == 0)) && ((object_ptr = FUN_000f4db4(value, offset), object_ptr != 0)))
    {
      state = GT_LOAD_FN(Vcall_000f4e10_1, GT_LOAD_P(Vtable_000f4e10_ptr, object_ptr->ptr_0)->ptr_2c)(object_ptr);
      if (((-1) < state) && (state < status))
      {
        word = 1;
        status = state;
      }
    }
    offset = offset + 1;
    state = ((s32) offset) >> 5;
  }
  while (offset != 4);
  if (!word)
  {
    status = 0;
  }
  return status;
}
