/* GT PSP EBOOT 0x000910e0 - leaf helper */
#include "gen_sg2_c5.h"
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

u32 gen_sg2_c5_000910e0(GenObj_sg2_c5_arg0_286b3c *object, GenObj_sg2_c5_arg1_5d6480 *object2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  u32 offset;
  u32 offset2;
  u32 offset3;
  u32 offset4;
  u32 offset5;
  s32 word;
  s32 word2;
  s32 word3;
  s32 word4;
  u32 offset6;
  u32 offset7;
  u32 offset8;
  u32 offset9;
  u32 offset10;
  u32 offset11;
  u32 word5;
  u32 word6;
  u32 word7;
  u32 word8;
  u32 word9;
  u32 word10;
  GenObj_sg2_c5_000910e0_tmp22 *entry;
  GenObj_sg2_c5_000910e0_ptr *entry2;
  u32 offset12;
  u32 *handle;
  u32 word11;
  u32 word12;
  s32 offset13;
  word12 = 0;
  if (((s8) object->f_18) == '\0')
  {
    offset13 = object->f_0;
    handle = (void *) object2;
    entry = gen_callee_58ef51_00090b60(offset13);
    offset12 = entry->f_c;
    word12 = 1;
    if (object->f_8 < ((s32) ((((offset12 << 0x18) | (((offset12 >> 8) & 0xff) << 0x10)) | (((offset12 >> 0x10) & 0xff) << 8)) | (offset12 >> 0x18))))
    {
      entry2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, object->f_c_ptr)) + offset13);
      offset12 = (((s32)(__INTPTR_TYPE__) entry2) + 7U) & 3;
      entry = GT_LOAD_P(void, *((GT_PTR32(void) *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry2) + 7U) - offset12)));
      offset = (((s32)(__INTPTR_TYPE__) entry2) + 0xbU) & 3;
      offset13 = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry2) + 0xbU) - offset));
      offset2 = (((s32)(__INTPTR_TYPE__) entry2) + 0xfU) & 3;
      word = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry2) + 0xfU) - offset2));
      offset3 = (((s32)(__INTPTR_TYPE__) entry2) + 0x13U) & 3;
      word2 = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry2) + 0x13U) - offset3));
      offset4 = (((s32)(__INTPTR_TYPE__) entry2) + 0x17U) & 3;
      word3 = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry2) + 0x17U) - offset4));
      offset5 = (((s32)(__INTPTR_TYPE__) entry2) + 0x1bU) & 3;
      word4 = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry2) + 0x1bU) - offset5));
      offset6 = ((u32)(__INTPTR_TYPE__) (((void *) entry2) + 4)) & 3;
      word5 = *((u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) (((void *) entry2) + 4)) - offset6));
      offset7 = ((u32)(__INTPTR_TYPE__) (((void *) entry2) + 8)) & 3;
      word6 = *((u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) (((void *) entry2) + 8)) - offset7));
      word11 = entry2->f_1c;
      offset8 = ((u32)(__INTPTR_TYPE__) (((void *) entry2) + 0xc)) & 3;
      word7 = *((u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) (((void *) entry2) + 0xc)) - offset8));
      offset9 = ((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_000910e0_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 16))) & 3;
      word8 = *((u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_000910e0_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 16))) - offset9));
      offset10 = ((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_000910e0_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 20))) & 3;
      word9 = *((u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_000910e0_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 20))) - offset10));
      offset11 = ((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_000910e0_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 24))) & 3;
      word10 = *((u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_000910e0_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 24))) - offset11));
      object2->f_0 = entry2->f_0;
      GT_STORE_P(object2->f_4 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) entry) << ((3 - offset12) * 8)) | (((u32)(__INTPTR_TYPE__) object) & (((u32) (0xffffffffull >> ((offset12 + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset6) * 8))))) | (word5 >> (offset6 * 8))));
      object2->f_8 = (((offset13 << ((3 - offset) * 8)) | (((u32)(__INTPTR_TYPE__) handle) & (((u32) (0xffffffffull >> ((offset + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset7) * 8))))) | (word6 >> (offset7 * 8));
      object2->f_c = (((word << ((3 - offset2) * 8)) | (value3 & (((u32) (0xffffffffull >> ((offset2 + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset8) * 8))))) | (word7 >> (offset8 * 8));
      object2->f_10 = (((word2 << ((3 - offset3) * 8)) | (value4 & (((u32) (0xffffffffull >> ((offset3 + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset9) * 8))))) | (word8 >> (offset9 * 8));
      object2->f_14 = (((word3 << ((3 - offset4) * 8)) | (value5 & (((u32) (0xffffffffull >> ((offset4 + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset10) * 8))))) | (word9 >> (offset10 * 8));
      object2->f_18 = (((word4 << ((3 - offset5) * 8)) | (value6 & (((u32) (0xffffffffull >> ((offset5 + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset11) * 8))))) | (word10 >> (offset11 * 8));
      object2->f_1c = word11;
      object->f_8 = object->f_8 + 1;
      object->f_c = object->f_c + 0x20;
    }
    else
    {
      gen_callee_63a238_00090e10(object);
      word12 = 0;
    }
  }
  return word12;
}
