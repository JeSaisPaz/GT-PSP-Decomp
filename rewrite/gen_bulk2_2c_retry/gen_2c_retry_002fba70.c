/* GT PSP EBOOT 0x002fba70 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002fba70(u32 value, GenObj_2c_retry_arg1_4296af *value2, u32 value3, GenObj_2c_retry_arg1_4296af *value4, u32 value5)
{
  GenFrame_002fba70 frame;
  u8 word;
  s32 offset;
  u32 result;
  u32 word2;
  s32 offset2;
  s32 state;
  u32 *handle;
  u16 *handle2;
  u32 *handle3;
  GT_STORE_P(frame.f_48 , (void *) GT_LOAD_P(u8, value2->f_d8));
  GT_STORE_P(frame.f_4c , (void *) GT_LOAD_P(u8, value4->f_d8));
  offset = 0xc;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  offset = 0xc;
  do
  {
    word = offset != (-1);
    offset = offset + (-1);
  }
  while (word);
  handle2 = 0;
  if (GT_LOAD_P(GenObj_2c_retry_GenObjNest_002fba70_1, frame.f_48)->f_7e != 0)
  {
    GT_STORE_P(frame.f_44 , ((void *) value4) + 0x20);
    GT_STORE_P(frame.f_40 , ((void *) value2) + 0x20);
    handle3 = ((void *) GT_LOAD_P(GenObj_2c_retry_GenObjNest_002fba70_1, frame.f_48)) + 0x27c;
    offset = 0;
    do
    {
      gen_callee_7d6929_002fb7e0(value2, frame.f_210, offset, value4, GT_LOAD_P(void, frame.f_44), frame.f_228);
      frame.f_50 = ((*handle3) & 0xfff) >> 8;
      if (GT_LOAD_P(GenObj_2c_retry_GenObjNest_002fba70_1, frame.f_4c)->f_7e != 0)
      {
        handle = ((void *) GT_LOAD_P(GenObj_2c_retry_GenObjNest_002fba70_1, frame.f_4c)) + 0x27c;
        offset2 = 0;
        do
        {
          gen_callee_7d6929_002fb7e0(value4, frame.f_130, offset2, value2, GT_LOAD_P(void, frame.f_40), frame.f_21c);
          word2 = *handle;
          handle = ((void *) handle) + 512;
          frame.f_230 = 0;
          frame.f_22c = 0;
          result = gen_callee_6b7524_002f9a58(value2, value, value3, offset, frame.f_130, (word2 & 0xfff) >> 8, frame.f_21c, value4, value5, offset2, handle2, &frame.f_22c);
          result = gen_callee_831147_002f9a58(value4, value, value5, offset2, frame.f_210, frame.f_50, frame.f_228, value2, value3, offset, result, &frame.f_230);
          result = gen_callee_0e6fa9_002f9cd8(value2, value, value3, offset, frame.f_130, frame.f_21c, value4, value5, offset2, result, frame.f_22c);
          state = offset2 + 1;
          handle2 = gen_callee_cba430_002f9cd8(value4, value, value5, offset2, frame.f_210, frame.f_228, value2, value3, offset, result, frame.f_230);
          offset2 = state;
        }
        while (state < ((s32) ((u32) (*((u16 *) (((void *) GT_LOAD_P(GenObj_2c_retry_GenObjNest_002fba70_1, frame.f_4c)) + 0x7e))))));
      }
      offset = offset + 1;
      handle3 = ((void *) handle3) + 512;
    }
    while (offset < ((s32) ((u32) (*((u16 *) (((void *) GT_LOAD_P(GenObj_2c_retry_GenObjNest_002fba70_1, frame.f_48)) + 0x7e))))));
    if (handle2 != 0)
    {
      *handle2 = (*handle2) | 1;
      gen_callee_18af43_002fd2d8(handle2, value);
    }
  }
  return (u8) (handle2 != 0);
}
