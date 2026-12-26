/* GT PSP EBOOT 0x002c9d14 - tear down the mpeg stream channels and buffers */
#include "r5u_core.h"

void r5u_core_002c9d14(R5uObj_002c9d14_value *value)
{
  s32 i;
  s32 count;
  u8 *slot;
  R5uObj_002c9d14_tmp *entry;
  count = value->f_328;
  if (count > 0)
  {
    i = 0;
    do
    {
      r5u_callee_002c955c(value, i);
      count = value->f_328;
      i = i + 1;
    }
    while (i < count);
  }
  count = value->f_32c;
  if (count > 0)
  {
    i = 0;
    do
    {
      r5u_callee_002c9c90(value, i);
      count = value->f_32c;
      i = i + 1;
    }
    while (i < count);
  }
  count = value->f_328;
  if (count > 0)
  {
    i = 0;
    slot = (u8 *) value;
    do
    {
      entry = (R5uObj_002c9d14_tmp *) slot;
      i = i + 1;
      sceMpegAvcDecodeFlush(value->f_244);
      r5u_callee3_00331254(entry->f_410);
      if (entry->f_3ec != 0)
      {
        sceMpegFreeAvcEsBuf(value->f_244, entry->f_3ec);
      }
      entry->f_3ec_u32 = 0;
      if (entry->f_3f4 != 0)
      {
        sceMpegUnRegistStream(value->f_244, entry->f_3f4);
      }
      entry->f_3f4_u32 = 0;
      slot = slot + 0xec;
    }
    while (i < (s32) value->f_328);
    count = value->f_32c;
  }
  if (count > 0)
  {
    i = 0;
    slot = (u8 *) value;
    do
    {
      entry = (R5uObj_002c9d14_tmp *) slot;
      i = i + 1;
      if (entry->f_4d4 != 0)
      {
        r5u_callee3_00331254(entry->f_4d4);
        entry->f_4d4_u32 = 0;
      }
      if (entry->f_4dc != 0)
      {
        sceMpegUnRegistStream(value->f_244, entry->f_4dc);
      }
      entry->f_4dc_u32 = 0;
      slot = slot + 0xf0;
    }
    while (i < (s32) value->f_32c);
  }
  if (value->f_160 != 0)
  {
    r5u_callee_00308778((u8 *) value + 0x40);
    value->f_160_u8 = 0;
  }
  value->f_15c = 0;
  value->f_158 = 0;
  value->f_330 = 0;
  value->f_328 = 0;
  value->f_32c = 0;
  if (((u8) value->f_162) != 0)
  {
    sceMpegDelete(value->f_244);
    sceMpegRingbufferDestruct((u8 *) value + 0x1c0);
    value->f_162_u8 = 0;
  }
  if (value->f_31c != 0)
  {
    r5u_callee3_00331254(value->f_31c);
    value->f_31c_u32 = 0;
  }
  if (value->f_30c != 0)
  {
    r5u_callee3_00331254(value->f_30c);
    value->f_30c = 0;
  }
  if (value->f_314 != 0)
  {
    r5u_callee3_00331254(value->f_314);
    value->f_314 = 0;
  }
  return;
}
