/* GT PSP EBOOT 0x00087d14 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00087d14(GenObj_front_08_arg0_af05e4 *value, void *value2, u16 *object3, s32 value4, u32 value5_word, u32 value6_word)
{
  u8 value5 = (u8) value5_word;
  u8 value6 = (u8) value6_word;
  GenFrame_00087d14 frame;
  u16 result;
  u8 word;
  s32 offset;
  GenObj_front_08_00087d14_ptr *entry;
  u32 result2;
  s32 state;
  u32 result3;
  u16 *handle;
  offset = gen_callee_74adb5_000d0c50(((void *) GT_LOAD_P(void, value->f_4_ptr)) + 4);
  if (offset == 0)
  {
    offset = 0;
    if (value4 < 1)
    {
      return;
    }
    result = *object3;
    handle = object3;
    while (1)
    {
      entry = gen_callee_2c2ba1_000d6588(value->f_4, result);
      if (entry != 0)
      {
        if (value6 == '\0')
        {
          GT_LOAD_FN(GenVfn_00087d14_1, GT_LOAD_P(GenVt_00087d14_ptr, entry->f_0)->f_1c)(entry, 1);
          GT_LOAD_FN(GenVfn_00087d14_1, GT_LOAD_P(GenVt_00087d14_ptr, entry->f_0)->f_14)(entry, 0);
        }
        else
        {
          GT_LOAD_FN(GenVfn_00087d14_1, GT_LOAD_P(GenVt_00087d14_ptr, entry->f_0)->f_1c)(entry, 1);
          GT_LOAD_FN(GenVfn_00087d14_2, GT_LOAD_P(GenVt_00087d14_ptr, entry->f_0)->f_18)(entry, 1, 0x50);
        }
      }
      handle = ((void *) handle) + 2;
      offset = offset + 1;
      if (value4 == offset)
        break;
      result = *handle;
    }

  }
  else
    if (value4 < 1)
  {
    return;
  }
  frame.f_40 = value5 ^ 1;
  word = 0;
  offset = 0;
  result = *object3;
  handle = object3;
  while (1)
  {
    result2 = gen_callee_b6c6e3_000d6788(value->f_4, result);
    gen_callee_19f650_000cc918(result2);
    state = gen_callee_017607_000d2204(value2);
    if (state == 0)
    {
      state = gen_callee_03e61e_000d72c8(value->f_4, result);
      if (state != 0)
      {
        word = 1;
        gen_callee_f95140_00113ab0(value->f_8);
        result3 = value->f_4;
        result2 = gen_callee_f6f7ed_000d1938(value2);
        gen_callee_8520ad_000d2fd4(result3, result2, frame.f_40 & 0xff, 0x22);
      }
    }
    else
      if (state == 1)
    {
      word = 1;
      gen_callee_f95140_00113ab0(value->f_8);
      result3 = value->f_4;
      result2 = gen_callee_f6f7ed_000d1938(value2);
      gen_callee_8520ad_000d2fd4(result3, result2, frame.f_40 & 0xff, 0x22);
    }
    offset = offset + 1;
    handle = ((void *) handle) + 2;
    if ((value4 == offset) || word)
      break;
    result = *handle;
  }

  offset = 0;
  result = *object3;
  while (1)
  {
    frame.f_d8 = (u32) result;
    frame.f_e0[0] = 0x25;
    offset = offset + 1;
    object3 = ((void *) object3) + 2;
    frame.f_d4 = 0x22;
    frame.f_d0 = value5;
    frame.f_cf = gen_callee_03e61e_000d72c8(value->f_4, frame.f_d8);
    gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_e0);
    if (value4 == offset)
      break;
    result = *object3;
  }

  return;
}
