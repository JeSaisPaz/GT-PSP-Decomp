/* GT PSP EBOOT 0x000eebe8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000eebe8_op(GenObj_rem_arg0_471a2a *value)
{
  u32 word;
  u32 *handle;
  u32 offset;
  GenObj_rem_000eebe8_tmp3 *entry;
  s32 offset2;
  u32 eoff;
  value->f_8 = 0xffff;
  eoff = 0;
  offset = 1;
  value->f_a = 0;
  do
  {
    handle = (u32 *) (void *) (((u8 *) GT_LOAD_P(GenObj_rem_GenObjNest_000eebe8_1, value->f_4)) + eoff);
    eoff = eoff + 0x40U;
    word = offset & 0x1fff;
    offset = offset + 1;
    *handle = ((*handle) & 0xffffe000) | word;
  }
  while (offset != 0x100);
  offset2 = 0;
  GT_LOAD_P(GenObj_rem_GenObjNest_000eebe8_1, value->f_4)->f_3fc0 = (GT_LOAD_P(GenObj_rem_GenObjNest_000eebe8_1, value->f_4)->f_3fc0 & 0xffffe000) | 0x1fff;
  entry = (void *) value;
  do
  {
    offset2 = offset2 + 1;
    entry->f_c = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset2 != 6);
  GT_STORE_P(value->f_198_ptr3 , (void *) 0x1234);
  return;
}
