/* GT PSP EBOOT 0x0008cd80 - leaf helper */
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

void gen_sg2_chunk4_0008cd80(void *value, u32 value2, u32 value3, u32 value4, s32 value5)
{
  u32 *handle;
  GenObj_sg2_chunk4_0008cd80_tmp *entry;
  GenObj_sg2_chunk4_0008cd80_tmp2 *handle2;
  GenObj_sg2_chunk4_0008cd80_tmp3 *entry2;
  u32 word;
  s32 offset;
  GenObj_sg2_chunk4_0008cd80_tmp6 *handle3;
  u64 result;
  GenObj_sg2_chunk4_0008cd80_tmp6 *entry3;
  GenObj_sg2_chunk4_0008cd80_tmp2 *result2;
  gen_callee_eef03f_0008ccc8(value);
  entry = gen_callee_105d27_0008b548(value);
  entry->f_64 = value5 << 0x18;
  entry->f_e0 = (((value2 << 0x18) | (((value2 >> 8) & 0xff) << 0x10)) | (((value2 >> 0x10) & 0xff) << 8)) | (value2 >> 0x18);
  result = gen_callee_c7de8e_00329ee4();
  word = (u32) (((u64) result) >> 0x20);
  entry3 = (GenObj_sg2_chunk4_0008cd80_tmp6 *)(__INTPTR_TYPE__) ((u32) result);
  entry->f_18 = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  GT_STORE_P(entry->f_1c , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) entry3) << 0x18) | (((((u32)(__INTPTR_TYPE__) entry3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) entry3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) entry3) >> 0x18)));
  gen_callee_b49039_0008c068(value);
  result2 = (GenObj_sg2_chunk4_0008cd80_tmp2 *) gen_callee_f79299_0008c95c(value, 0);
  handle3 = GT_LOAD_P(GenObj_sg2_chunk4_0008cd80_tmp6, result2->f_c);
  entry2 = gen_callee_6f54c3_000db13c(value3, value4);
  entry3 = (GenObj_sg2_chunk4_0008cd80_tmp6 *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle3) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle3) >> 0x18));
  entry3->f_7c = entry2->f_7c;
  offset = 0;
  handle2 = (void *) entry2;
  do
  {
    handle = (void *) (((void *) handle2) + 0x80);
    offset = offset + 1;
    handle2 = ((void *) handle2) + 4;
    entry3->f_80 = *handle;
    entry3 = (GenObj_sg2_chunk4_0008cd80_tmp6 *)(((u8 *) entry3) + 4);
  }
  while (offset != 0x10);
  handle3 = (void *) GT_LOAD_P(void, entry2->f_7c_ptr);
  GT_STORE_P(entry->f_78 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle3) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle3) >> 0x18)));
  handle3 = (void *) GT_LOAD_P(void, entry2->f_7c_ptr);
  entry->f_70 = 0xffff;
  GT_STORE_P(entry->f_88 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle3) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle3) >> 0x18)));
  return;
}
