/* GT PSP EBOOT 0x00249c8c - leaf helper */
#include "r4u_io.h"

s16 *r4u_io_00249c8c(R4uObj_00249c8c_value *value, s32 value2)
{
  s32 offset;
  s16 *handle;
  s32 offset2;
  s32 state;
  s32 word;
  state = value->f_7 + (-1);
  if (state < 1)
  {
    offset = 0;
  }
  else
  {
    offset = 0;
    word = state;
    do
    {
      offset2 = state / 2;
      if ((*((s16 *) ((offset2 * 10) + GT_LOAD_P(void, value->f_c)))) < value2)
      {
        offset = offset2 + 1;
        offset2 = word;
      }
      state = offset2 + offset;
      word = offset2;
    }
    while (offset < offset2);
  }
  handle = GT_LOAD_P(void, value->f_c) + (offset * 10);
  if ((*handle) != value2)
  {
    handle = 0;
  }
  return handle;
}
