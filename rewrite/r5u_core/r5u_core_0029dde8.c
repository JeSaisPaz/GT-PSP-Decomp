/* GT PSP EBOOT 0x0029dde8 - leaf helper */
#include "r5u_core.h"

void r5u_core_0029dde8(R5uObj_0029dde8_object *object, R5uObj_0029dde8_object2 *object2)
{
  R5uFrame_0029dde8 frame;
  u8 word;
  u32 word2;
  u32 word3;
  u8 *cursor;
  cursor = frame.f_20;
  GT_LOAD_FN(R5uVfn_0029dde8_1, GT_LOAD_P(R5uVt_0029dde8_object, object->f_0)->f_110)(object, frame.f_20, 8);
  object2->f_0 = 0;
  word2 = 0;
  word3 = 0;
  object2->f_4 = 0;
  do
  {
    word3 = (word2 >> 0x18) | (word3 << 8);
    word = *cursor;
    cursor = cursor + 1;
    word2 = (word2 << 8) | ((u32) word);
  }
  while (cursor != frame.f_20 + sizeof(frame.f_20));
  object2->f_0 = word2;
  object2->f_4 = word3;
  return;
}
