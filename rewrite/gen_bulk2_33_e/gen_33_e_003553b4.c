/* GT PSP EBOOT 0x003553b4 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003553b4(GenObj_33_e_arg0_1b2fcb *value)
{
  u16 word;
  u16 word2;
  u32 word3;
  GenObj_33_e_003553b4_ptr *entry;
  word3 = value->f_128;
  entry = GT_LOAD_P(GenObj_33_e_003553b4_ptr, value->f_5c);
  word = value->f_d6;
  word2 = value->f_d8;
  entry->f_0 = (value->f_118 >> 8) | 0x44000000;
  entry->f_4 = (word3 >> 8) | 0x47000000;
  entry->f_8 = word | 0xd6000000;
  entry->f_c = word2 | 0xd7000000;
  GT_STORE_P(value->f_5c , ((void *) entry) + 0x10);
  return;
}
