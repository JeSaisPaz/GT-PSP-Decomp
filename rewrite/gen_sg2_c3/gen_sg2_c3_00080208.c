/* GT PSP EBOOT 0x00080208 - leaf helper */
#include "gen_sg2_c3.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c3_00080208(GenObj_sg2_c3_arg0_27b257 *value)
{
  GenObj_sg2_c3_00080208_ptr *entry;
  s32 offset;
  u8 *handle;
  GenObj_sg2_c3_00080208_tmp2 *entry2;
  value->f_4c = 0;
  value->f_50 = 0;
  gen_callee_ba8ee3_0009cbd8(0, ((void *) value) + 0x54, ((void *) value) + 0x130, 0);
  gen_callee_cb385f_0009bba0(((void *) value) + 0x130);
  gen_callee_cb385f_0009bba0(((void *) value) + 0xc08);
  value->f_16e8 = GenBitsF32((u32) 0x3f800000);
  value->f_16ec = (value->f_16ec & 0xfffffffc) | 4;
  handle = ((void *) value) + 0x171c;
  entry2 = (GenObj_sg2_c3_00080208_tmp2 *) 0x10;
  value->f_16f0 = 0xffffffff;
  value->f_16e0 = 0;
  value->f_16e4 = 0;
  value->f_16f4 = 0;
  value->f_16f8 = 0;
  do
  {
    *handle = 0;
    offset = 0;
    entry = (void *) handle;
    do
    {
      offset = offset + 1;
      entry->f_2 = 0xffff;
      entry = (void *) (&entry->f_2);
    }
    while (offset != 0x12);
    entry2 = (GenObj_sg2_c3_00080208_tmp2 *) (((u8 *) entry2) + (-1));
    handle = (u8 *) (((u8 *) handle) + 0x26);
  }
  while (entry2 != 0);
  offset = 0;
  entry2 = (void *) value;
  do
  {
    offset = offset + 1;
    entry2->f_40 = 0;
    entry2 = (GenObj_sg2_c3_00080208_tmp2 *) (((u8 *) entry2) + 4);
  }
  while (offset != 3);
  offset = 4;
  entry2 = (void *) value;
  do
  {
    offset = offset + (-1);
    value->f_dc4 = 1;
    value = (GenObj_sg2_c3_arg0_27b257 *) (((u8 *) value) + 0xb8);
    entry2->f_16fc = 0;
    entry2->f_170c = 0;
    entry2 = (GenObj_sg2_c3_00080208_tmp2 *) (((u8 *) entry2) + 4);
  }
  while (offset != 0);
  return;
}
