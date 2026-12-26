/* GT PSP EBOOT 0x003e1dc0 - leaf helper */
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

void *gen_3d_retry_003e1dc0(GenObj_3d_retry_arg0_48ce8a *value, void *value2, void *value3)
{
  GenFrame_003e1dc0 frame;
  u32 *handle;
  s32 state;
  u32 word;
  GenObj_3d_retry_003e1dc0_tmp3 *entry;
  GenObj_3d_retry_003e1dc0_tmp4 *entry2;
  s32 offset;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  state = ((s32) ((u32) (((s32) (((u8 *) ((void *) GT_LOAD_P(u8, value->f_4))) - ((u8 *) ((void *) value3)))) >> 3) * 0xcccccccdu));
  entry = value2;
  if (0 < state)
  {
    offset = 0;
    entry2 = value3;
    do
    {
      word3 = entry2->f_c;
      word2 = entry2->f_10;
      word = entry2->f_8;
      word5 = entry2->f_14;
      word4 = entry2->f_18;
      word6 = entry2->f_1c;
      entry->f_4 = entry2->f_4;
      offset = offset + 1;
      entry->f_8 = word;
      entry->f_c = word3;
      entry->f_10 = word2;
      entry->f_14 = word5;
      entry->f_18 = word4;
      entry->f_1c = word6;
      handle = (void *) (((void *) entry2) + 0x20);
      word = entry2->f_24;
      entry2 = ((void *) entry2) + 0x28;
      entry->f_20 = *handle;
      entry->f_24 = word;
      entry = ((void *) entry) + 0x28;
    }
    while (state != offset);
  }
  gen_callee_22deb3_003e193c(entry, GT_LOAD_P(u8, value->f_4), frame.f_20);
  GT_STORE_P(value->f_4_ptr2 , ((u8 *) GT_LOAD_P(u8, value->f_4)) - (((u32) (((u8 *) value3) - ((u8 *) value2))) & 0xfffffff8U));
  return value2;
}
