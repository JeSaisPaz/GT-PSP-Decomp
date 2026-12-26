/* GT PSP EBOOT 0x003e1cb8 - leaf helper */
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

void *gen_3d_retry_003e1cb8(GenObj_3d_retry_arg0_48ce8a *value, void *value2, void *value3)
{
  GenFrame_003e1cb8 frame;
  u32 word;
  GenObj_3d_retry_003e1cb8_tmp2 *entry;
  GenObj_3d_retry_003e1cb8_tmp2 *entry2;
  s32 offset;
  s32 state;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  state = ((s32) (((u8 *) ((void *) GT_LOAD_P(u8, value->f_4))) - ((u8 *) ((void *) value3)))) >> 6;
  entry2 = value2;
  if (0 < state)
  {
    offset = 0;
    entry = value3;
    do
    {
      word3 = entry->f_c;
      word2 = entry->f_10;
      word5 = entry->f_14;
      word4 = entry->f_18;
      word6 = entry->f_1c;
      word = entry->f_4;
      entry2->f_8 = entry->f_8;
      offset = offset + 1;
      entry2->f_c = word3;
      entry2->f_10 = word2;
      entry2->f_14 = word5;
      entry2->f_18 = word4;
      entry2->f_1c = word6;
      entry2->f_4 = word;
      gen_callee_ed155b_001f7570(((void *) entry2) + 0x20, ((void *) entry) + 0x20);
      gen_callee_ed155b_001f7570(((void *) entry2) + 0x30, ((void *) entry) + 0x30);
      entry = ((void *) entry) + 0x40;
      entry2 = ((void *) entry2) + 0x40;
    }
    while (state != offset);
  }
  gen_callee_2ca55a_003e1988(entry2, GT_LOAD_P(u8, value->f_4), frame.f_40);
  GT_STORE_P(value->f_4_ptr2 , ((u8 *) GT_LOAD_P(u8, value->f_4)) - (((u32) (((u8 *) value3) - ((u8 *) value2))) & 0xffffffc0U));
  return value2;
}
