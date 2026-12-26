/* GT PSP EBOOT 0x0029dc8c - leaf helper */
#include "r5u_core.h"

void *r5u_core_0029dc8c(R5uObj_0029dc8c_object *object, u32 value2, u32 value3, s32 value4)
{
  R5uFrame_0029dc8c frame;
  u8 word;
  u32 offset;
  u8 *cursor;
  (void) value2;
  cursor = frame.f_20;
  offset = 0x38;
  do
  {
    word = ((u8) ((value4 << 1) << ((~offset) & 0x1f))) | ((u8) (value3 >> (offset & 0x1f)));
    if ((offset & 0x20) != 0)
    {
      word = (u8) (value4 >> (offset & 0x1f));
    }
    offset = offset - 8;
    *cursor = word;
    cursor = cursor + 1;
  }
  while (offset != 0xfffffff8);
  return GT_LOAD_FN(R5uVfn_0029dc8c_1, GT_LOAD_P(R5uVt_0029dc8c_object, object->f_0)->f_10c)(object, frame.f_20, 8, gt_ptr_from_u32(value4));
}
