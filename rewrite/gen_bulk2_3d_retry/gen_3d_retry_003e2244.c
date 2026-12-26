/* GT PSP EBOOT 0x003e2244 - leaf helper */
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

void *gen_3d_retry_003e2244(GenObj_3d_retry_arg0_48ce8a *value, void *value2, GenObj_3d_retry_arg2_d3db22 *value3)
{
  GenFrame_003e2244 frame;
  s32 state;
  u32 word;
  u32 word2;
  GenObj_3d_retry_003e2244_tmp4 *entry;
  void *handle;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  state = ((s32) ((u32) (((s32) (((u8 *) ((void *) GT_LOAD_P(u8, value->f_4))) - ((u8 *) ((void *) value3)))) >> 5) * 0xaaaaaaabu));
  GT_STORE_P(frame.f_3c , (void *) (&value->f_4));
  handle = value2;
  GT_STORE_P(frame.f_40 , value3);
  GT_STORE_P(frame.f_38 , value);
  if (0 < state)
  {
    offset = 0;
    word = value3->f_4;
    entry = value2;
    while (1)
    {
      word2 = value3->f_8;
      fvalue2 = value3->f_c;
      fvalue = value3->f_10;
      fvalue4 = value3->f_14;
      fvalue3 = value3->f_18;
      fvalue5 = value3->f_1c;
      entry->f_4 = word;
      offset = offset + 1;
      entry->f_8 = word2;
      entry->f_c = fvalue2;
      entry->f_10 = fvalue;
      entry->f_14 = fvalue4;
      entry->f_18 = fvalue3;
      entry->f_1c = fvalue5;
      handle = ((void *) entry) + 0x60;
      if ((((void *) entry) + 0x20) != (((void *) value3) + 0x20))
      {
        gen_callee_faee2c_001601c4(((void *) entry) + 0x20, ((void *) value3) + 0x20);
        entry->f_30 = value3->f_30;
      }
      if ((((u8 *) entry) + 0x40) != (((u8 *) value3) + 0x40))
      {
        gen_callee_faee2c_001601c4(((u8 *) entry) + 0x40, ((u8 *) value3) + 0x40);
        entry->f_50 = value3->f_50;
      }
      if (state == offset)
        break;
      word = value3->f_64;
      value3 = (GenObj_3d_retry_arg2_d3db22 *) (((u8 *) value3) + 0x60);
      entry = handle;
    }

  }
  gen_callee_9e3dc7_003e19d4(handle, GT_LOAD_P(GenObj_3d_retry_GenObjNest_003e2244_1, frame.f_3c)->f_0, frame.f_50);
  GT_STORE_P(GT_LOAD_P(GenObj_3d_retry_arg0_48ce8a, frame.f_38)->f_4_ptr2 , ((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_3d_retry_arg0_48ce8a, frame.f_38)->f_4_ptr1)) - (((u32) (((u8 *) GT_LOAD_P(GenObj_3d_retry_arg2_d3db22, frame.f_40)) - ((u8 *) value2))) & 0xffffffe0U));
  return value2;
}
