/* GT PSP EBOOT 0x003e254c - leaf helper */
#include "gen_bulk2_3d_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_3d_retry_003e254c(u32 *object, s32 value2, GenObj_3d_retry_arg2_cafcb8 *value3)
{
  u32 word;
  GenObj_3d_retry_003e254c_ptr *entry;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if (value2 != 0)
  {
    offset = 0;
    entry = (void *) object;
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        fvalue2 = value3->f_c;
        fvalue = value3->f_10;
        word = value3->f_8;
        fvalue4 = value3->f_14;
        fvalue3 = value3->f_18;
        fvalue5 = value3->f_1c;
        entry->f_4 = value3->f_4;
        entry->f_8 = word;
        entry->f_c = fvalue2;
        entry->f_10 = fvalue;
        entry->f_14 = fvalue4;
        entry->f_18 = fvalue3;
        entry->f_1c = fvalue5;
        GT_STORE_P(entry->f_0 , gen_tbl_004c9e00);
        entry->f_20 = value3->f_20;
        entry->f_24 = value3->f_24;
        entry->f_28 = value3->f_28;
        entry->f_2c = value3->f_2c;
      }
      object = object + 12;
      entry = ((void *) entry) + 0x30;
    }
    while (value2 != offset);
  }
  return;
}
