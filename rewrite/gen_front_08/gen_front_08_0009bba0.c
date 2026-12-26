/* GT PSP EBOOT 0x0009bba0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009bba0(GenObj_front_08_arg0_e2a88f *value)
{
  u8 word;
  GenObj_front_08_0009bba0_ptr *entry;
  s32 offset;
  entry = (void *) (((void *) value) + 0x138);
  offset = 3;
  do
  {
    offset = offset + (-1);
    entry->f_0 = 0;
    entry->f_4 = 0x3f800000;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry = ((void *) entry) + 0x10;
  }
  while (offset != (-1));
  offset = 2;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  offset = 3;
  do
  {
    word = offset != 0;
    offset = offset + (-1);
  }
  while (word);
  value->f_ac4 = 0xff;
  value->f_ac0 = (value->f_ac0 & 0xff) | 0xffffff00;
  value->f_ac5 = 0;
  return;
}
