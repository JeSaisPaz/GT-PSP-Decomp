/* GT PSP EBOOT 0x000f5350 - leaf helper */
#include "p2r5_b03_00.h"
void p2r5_p2r5_b03_00_000f5350(void *value)
{
  s32 word;
  LocalView_p2r5_b03_00_000f5350_ptr *object_ptr;
  u32 offset;
  offset = 0;
  word = 0;
  do
  {
    if (((((s32) offset) < 0) || ((((*((s32 *) (((word * 4) + value) + 0x2c))) >> (offset & 0x1f)) & 1U) == 0)) && ((object_ptr = FUN_000f4d58(value, offset), object_ptr != 0)))
    {
      GT_LOAD_FN(Vcall_000f5350_1, GT_LOAD_P(Vtable_000f5350_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
    }
    offset = offset + 1;
    word = ((s32) offset) >> 5;
  }
  while (offset != 4);
  return;
}
