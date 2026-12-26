/* GT PSP EBOOT 0x002e28d8 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002e28d8(GenObj_2c_d_arg0_b8ffac *object)
{
  u16 *cursor;
  s32 offset;
  object->f_0 = 0;
  cursor = ((void *) object) + 0x1a;
  offset = 0x17;
  object->f_2 = 0;
  do
  {
    offset = offset + (-1);
    *cursor = 0;
    cursor = cursor + 1;
  }
  while ((-1) < offset);
  offset = 3;
  do
  {
    offset = offset + (-1);
    object->f_22 = 0x1000;
    object->f_24 = 1000;
    object = ((void *) object) + 0xc;
  }
  while ((-1) < offset);
  return;
}
