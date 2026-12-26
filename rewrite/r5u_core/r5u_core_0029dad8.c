/* GT PSP EBOOT 0x0029dad8 - leaf helper */
#include "r5u_core.h"

void r5u_core_0029dad8(R5uObj_0029dad8_object *object, u16 *object2)
{
  R5uFrame_0029dad8 frame;
  u16 word;
  u8 *cursor;
  cursor = frame.f_20;
  GT_LOAD_FN(R5uVfn_0029dad8_1, GT_LOAD_P(R5uVt_0029dad8_object, object->f_0)->f_110)(object, frame.f_20, 2);
  *object2 = 0;
  word = 0;
  do
  {
    word = (word << 8) | ((u16) (*cursor));
    cursor = cursor + 1;
  }
  while (cursor != frame.f_20 + sizeof(frame.f_20));
  *object2 = word;
  return;
}
