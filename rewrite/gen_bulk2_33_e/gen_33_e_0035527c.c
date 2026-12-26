/* GT PSP EBOOT 0x0035527c - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_0035527c(GenObj_33_e_arg0_fc5ea1 *value)
{
  u32 state;
  u32 *handle;
  u32 state2;
  GenObj_33_e_0035527c_ptr2 *entry;
  u32 state3;
  u32 word;
  u32 word2;
  state = value->f_f8;
  state2 = value->f_fc;
  word = value->f_104;
  word2 = value->f_108;
  if (state == 0)
  {
    state3 = 10;
    word = 0;
  }
  else
  {
    state3 = state & 0xf;
    if (state == 1)
    {
      word = 0xffffff;
      state3 = 10;
    }
  }
  if (state2 == 0)
  {
    state = 10;
    word2 = 0;
  }
  else
  {
    state = state2 & 0xf;
    if (state2 == 1)
    {
      word2 = 0xffffff;
      state = 10;
    }
  }
  entry = GT_LOAD_P(GenObj_33_e_0035527c_ptr2, value->f_5c);
  entry->f_0 = (((state << 4) | ((value->f_100 & 7) << 8)) | 0xdf000000) | state3;
  handle = &entry->f_4;
  if (state3 == 10)
  {
    entry->f_4 = (word & 0xffffff) | 0xe0000000;
    handle = ((void *) entry) + 8;
  }
  if (state == 10)
  {
    *handle = (word2 & 0xffffff) | 0xe1000000;
    handle = ((void *) handle) + 4;
  }
  GT_STORE_P(value->f_5c , (void *) handle);
  return;
}
