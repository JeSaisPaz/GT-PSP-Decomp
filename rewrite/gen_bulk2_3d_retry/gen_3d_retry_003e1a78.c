/* GT PSP EBOOT 0x003e1a78 - leaf helper */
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

u8 *gen_3d_retry_003e1a78(GenObj_3d_retry_arg0_ca059a *value, u8 *value2, u8 *value3)
{
  GenFrame_003e1a78 frame;
  u32 handle;
  u32 word;
  void *cursor;
  u32 *cursor2;
  u32 *cursor3;
  s32 offset;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  handle = (((s32) ((u32) (((u32) (((s32) (((u8 *) GT_LOAD_P(void, value->f_4)) - ((u8 *) value3))) >> 4))) * 0xaaaaaaabu)));
  cursor = value2;
  if (0 < handle)
  {
    offset = 0;
    cursor3 = (void *) (value2 + 0x2c);
    cursor2 = (void *) (value3 + 0x2c);
    do
    {
      word3 = cursor2[-8];
      word2 = cursor2[-7];
      word = cursor2[-9];
      word5 = cursor2[-6];
      word4 = cursor2[-5];
      word6 = cursor2[-4];
      cursor3[-10] = cursor2[-10];
      offset = offset + 1;
      cursor = cursor + 0x30;
      cursor3[-9] = word;
      cursor3[-8] = word3;
      cursor3[-7] = word2;
      cursor3[-6] = word5;
      cursor3[-5] = word4;
      cursor3[-4] = word6;
      cursor3[-3] = cursor2[-3];
      cursor3[-2] = cursor2[-2];
      cursor3[-1] = cursor2[-1];
      word = *cursor2;
      cursor2 = cursor2 + 12;
      *cursor3 = word;
      cursor3 = cursor3 + 12;
    }
    while (handle != ((u32) offset));
  }
  gen_callee_e87551_003e18f0(cursor, GT_LOAD_P(void, value->f_4), frame.f_20);
  GT_STORE_P(value->f_4_ptr1 , ((u8 *) GT_LOAD_P(void, value->f_4)) - (((u32) (((u8 *) value3) - ((u8 *) value2))) & 0xfffffff0U));
  return value2;
}
