/* GT PSP EBOOT 0x0008c554 - leaf helper */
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

u32 gen_sg2_chunk4_0008c554(GenObj_sg2_chunk4_arg0_aeb1f3 *object)
{
  u8 word;
  s32 offset;
  GenObj_sg2_chunk4_0008c554_tmp2 *handle;
  u32 word2;
  u32 word3;
  s32 offset2;
  GenObj_sg2_chunk4_0008c554_ptr *entry;
  u32 word4;
  s32 offset3;
  u32 word5;
  u32 word6;
  GenObj_sg2_chunk4_0008c554_tmp10 *entry2;
  u32 word7;
  GenObj_sg2_chunk4_0008c554_tmp2 *entry3;
  entry2 = GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp10, object->f_0);
  handle = (void *) GT_LOAD_P(void, entry2->f_4_ptr);
  entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18));
  word7 = 0;
  if (((u32)(__INTPTR_TYPE__) entry3) != 0)
  {
    word2 = (u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp2, entry2->f_f4);
    offset = -((s32)(__INTPTR_TYPE__) entry3);
    entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
    offset2 = 0;
    entry2->f_4 = 0;
    while (1)
    {
      word2 = entry2->f_f0;
      word = ((s32) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18))) <= offset2;
      offset2 = offset2 + 1;
      if (word)
        break;
      word2 = entry3->f_8;
      word2 = offset + ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
      entry3->f_8 = (((word2 * 0x1000000) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
      entry3 = (void *) (&entry3->f_10);
    }

    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp2, entry2->f_ec);
    offset2 = 0;
    entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18));
    while (1)
    {
      word2 = entry2->f_e8;
      word = ((s32) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18))) <= offset2;
      offset2 = offset2 + 1;
      if (word)
        break;
      word2 = entry3->f_8;
      word2 = offset + ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
      entry3->f_8 = (((word2 * 0x1000000) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
      entry3 = ((void *) entry3) + 0x20;
    }

    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp2, entry2->f_dc);
    entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18));
    for (offset2 = 0; word2 = entry2->f_d8, offset2 < ((s32) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18))); offset2 = offset2 + 1)
    {
      word2 = entry3->f_14;
      offset3 = 0;
      entry = (GenObj_sg2_chunk4_0008c554_ptr *)(__INTPTR_TYPE__) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
      while (1)
      {
        word2 = entry3->f_10;
        word = ((s32) ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18))) <= offset3;
        offset3 = offset3 + 1;
        if (word)
          break;
        word2 = entry->f_0;
        word3 = entry->f_4;
        word2 = offset + ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
        word3 = offset + ((((word3 << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18));
        entry->f_0 = (((word2 * 0x1000000) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
        entry->f_4 = (((word3 * 0x1000000) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18);
        entry = ((void *) entry) + 0x10;
      }

      word2 = entry3->f_14;
      word2 = offset + ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
      entry3->f_14 = (((word2 * 0x1000000) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
      word3 = entry3->f_c;
      word2 = entry3->f_8;
      word4 = entry3->f_4;
      word3 = offset + ((((word3 << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18));
      word2 = offset + ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
      word4 = offset + ((((word4 << 0x18) | (((word4 >> 8) & 0xff) << 0x10)) | (((word4 >> 0x10) & 0xff) << 8)) | (word4 >> 0x18));
      entry3->f_c = (((word3 * 0x1000000) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18);
      entry3->f_8 = (((word2 * 0x1000000) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
      entry3->f_4 = (((word4 * 0x1000000) | (((word4 >> 8) & 0xff) << 0x10)) | (((word4 >> 0x10) & 0xff) << 8)) | (word4 >> 0x18);
      entry3 = ((void *) entry3) + 0x20;
    }

    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp2, entry2->f_f4);
    word7 = 1;
    entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) (offset + ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
    GT_STORE_P(entry2->f_f4 , (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) entry3) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) entry3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) entry3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) entry3) >> 0x18)));
    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp2, entry2->f_ec);
    entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) (offset + ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
    GT_STORE_P(entry2->f_ec , (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) entry3) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) entry3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) entry3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) entry3) >> 0x18)));
    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp2, entry2->f_dc);
    entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) (offset + ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
    GT_STORE_P(entry2->f_dc , (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) entry3) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) entry3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) entry3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) entry3) >> 0x18)));
    word3 = entry2->f_cc;
    word2 = entry2->f_bc;
    word4 = entry2->f_ac;
    word5 = entry2->f_b4;
    word6 = entry2->f_a4;
    handle = GT_LOAD_P(GenObj_sg2_chunk4_0008c554_tmp2, entry2->f_a0);
    entry3 = (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) (offset + ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
    word3 = offset + ((((word3 << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18));
    word2 = offset + ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
    word4 = offset + ((((word4 << 0x18) | (((word4 >> 8) & 0xff) << 0x10)) | (((word4 >> 0x10) & 0xff) << 8)) | (word4 >> 0x18));
    word5 = offset + ((((word5 << 0x18) | (((word5 >> 8) & 0xff) << 0x10)) | (((word5 >> 0x10) & 0xff) << 8)) | (word5 >> 0x18));
    word6 = offset + ((((word6 << 0x18) | (((word6 >> 8) & 0xff) << 0x10)) | (((word6 >> 0x10) & 0xff) << 8)) | (word6 >> 0x18));
    GT_STORE_P(entry2->f_a0 , (GenObj_sg2_chunk4_0008c554_tmp2 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) entry3) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) entry3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) entry3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) entry3) >> 0x18)));
    entry2->f_cc = (((word3 * 0x1000000) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18);
    entry2->f_bc = (((word2 * 0x1000000) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
    entry2->f_ac = (((word4 * 0x1000000) | (((word4 >> 8) & 0xff) << 0x10)) | (((word4 >> 0x10) & 0xff) << 8)) | (word4 >> 0x18);
    entry2->f_b4 = (((word5 * 0x1000000) | (((word5 >> 8) & 0xff) << 0x10)) | (((word5 >> 0x10) & 0xff) << 8)) | (word5 >> 0x18);
    entry2->f_a4 = (((word6 * 0x1000000) | (((word6 >> 8) & 0xff) << 0x10)) | (((word6 >> 0x10) & 0xff) << 8)) | (word6 >> 0x18);
  }
  return word7;
}
