/* GT PSP EBOOT 0x0029da8c - leaf helper */
#include "r5u_core.h"

void *r5u_core_0029da8c(R5uObj_0029da8c_object *object, u32 value2)
{
  R5uFrame_0029da8c frame;
  u32 word;
  u32 offset;
  u8 *cursor;
  cursor = frame.f_20;
  offset = 8;
  do
  {
    word = offset & 0x1f;
    offset = offset - 8;
    *cursor = (s8) (((s32) (value2 & 0xffff)) >> word);
    cursor = cursor + 1;
  }
  while (offset != 0xfffffff8);
  return GT_LOAD_FN(R5uVfn_0029da8c_1, GT_LOAD_P(R5uVt_0029da8c_object, object->f_0)->f_10c)(object, frame.f_20, 2);
}
