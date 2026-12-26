/* GT PSP EBOOT 0x0029dc2c - leaf helper */
#include "r5u_core.h"

void r5u_core_0029dc2c(R5uObj_0029dc2c_object *object, u32 *object2)
{
  R5uFrame_0029dc2c frame;
  u8 word;
  u8 *cursor;
  u32 word2;
  cursor = frame.f_20;
  GT_LOAD_FN(R5uVfn_0029dc2c_1, GT_LOAD_P(R5uVt_0029dc2c_object, object->f_0)->f_110)(object, frame.f_20, 4);
  *object2 = 0;
  word2 = 0;
  do
  {
    word = *cursor;
    cursor = cursor + 1;
    word2 = (word2 << 8) | ((u32) word);
  }
  while (frame.f_1c != cursor);
  *object2 = word2;
  return;
}
