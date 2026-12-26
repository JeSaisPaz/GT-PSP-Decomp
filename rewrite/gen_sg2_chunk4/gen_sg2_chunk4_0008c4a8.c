/* GT PSP EBOOT 0x0008c4a8 - leaf helper */
#include "gen_sg2_chunk4.h"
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

void gen_sg2_chunk4_0008c4a8(GenObj_sg2_chunk4_arg0_ef65d6 *value)
{
  u8 word;
  GenObj_sg2_chunk4_0008c4a8_tmp *handle;
  u32 word2;
  u32 word3;
  s32 offset;
  s32 offset2;
  GenObj_sg2_chunk4_0008c4a8_tmp *entry;
  handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c4a8_tmp, value->f_4);
  offset2 = 0;
  if (((((((u32)(__INTPTR_TYPE__) handle) & 0xff) != 0) || (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) != 0)) || (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) != 0)) || ((((u32)(__INTPTR_TYPE__) handle) >> 0x18) != 0))
  {
    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c4a8_tmp, value->f_dc);
    word3 = value->f_d8;
    entry = (GenObj_sg2_chunk4_0008c4a8_tmp *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18));
    for (; offset2 < ((s32) ((((word3 << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18))); offset2 = offset2 + 1)
    {
      word2 = entry->f_10;
      offset = 0;
      do
      {
        word = offset < ((s32) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18)));
        offset = offset + 1;
      }
      while (word);
      entry = ((void *) entry) + 0x20;
    }

    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c4a8_tmp, value->f_e8);
    for (offset2 = 0; offset2 < ((s32) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18))); offset2 = offset2 + 1)
    {
    }

    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c4a8_tmp, value->f_f0);
    offset2 = 0;
    do
    {
      word = offset2 < ((s32) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
      offset2 = offset2 + 1;
    }
    while (word);
  }
  return;
}
