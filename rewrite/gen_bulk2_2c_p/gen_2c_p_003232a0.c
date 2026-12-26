/* GT PSP EBOOT 0x003232a0 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_003232a0(GenObj_2c_p_arg0_709d00 *value)
{
  u16 *cursor = GT_LOAD_P(void, value->f_14);
  s32 offset;
  offset = 0;
  do
  {
    *cursor = 0xffff;
    cursor = cursor + 1;
    offset = offset + 2;
  }
  while (offset != 0x200);
  value->f_1e = 0x8000;
  value->f_1c = 0x7fff;
  return;
}
