/* GT PSP EBOOT 0x00088750 - leaf helper */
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

void gen_sg2_chunk4_00088750(GenObj_sg2_chunk4_arg0_577b60 *value, u32 value2, u16 *object3, s32 value4, u32 value5, u32 value6_word)
{
  u8 value6 = (u8) value6_word;
  GenFrame_00088750 frame;
  u8 result;
  u8 word;
  s32 offset;
  GenObj_sg2_chunk4_00088750_tmp2 *handle;
  u32 result2;
  s32 state;
  GenObj_sg2_chunk4_00088750_ptr *entry;
  void *handle2;
  u32 state2;
  void *handle3;
  u32 result3;
  u16 *handle4;
  u32 result4;
  GenObj_sg2_chunk4_00088750_tmp2 *entry2;
  frame.f_38 = value5 & 0xff;
  frame.f_40 = value2;
  frame.f_3c = value4;
  offset = gen_callee_564066_000d0c50((GenObj_sg2_chunk4_GenObjNest_00088750_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4)) + 4));
  if (offset == 0)
  {
    offset = 0;
    handle4 = object3;
    if (frame.f_3c < 1)
    {
      return;
    }
    do
    {
      entry = gen_callee_dad83b_000d6588(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), *handle4);
      if (entry != 0)
      {
        if (value6 == '\0')
        {
          GT_LOAD_FN(GenVfn_00088750_1, GT_LOAD_P(GenVt_00088750_ptr, entry->f_0)->f_1c)(entry, 1);
          GT_LOAD_FN(GenVfn_00088750_1, GT_LOAD_P(GenVt_00088750_ptr, entry->f_0)->f_14)(entry, 1);
        }
        else
        {
          GT_LOAD_FN(GenVfn_00088750_1, GT_LOAD_P(GenVt_00088750_ptr, entry->f_0)->f_1c)(entry, 1);
          GT_LOAD_FN(GenVfn_00088750_2, GT_LOAD_P(GenVt_00088750_ptr, entry->f_0)->f_18)(entry, 1, 0x50);
        }
      }
      offset = offset + 1;
      handle4 = (u16 *) (((u8 *) handle4) + 2);
    }
    while (frame.f_3c != offset);
  }
  else
    if (frame.f_3c < 1)
  {
    return;
  }
  word = 0;
  offset = 0;
  do
  {
    result3 = (u32) (*object3);
    entry2 = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), result3);
    result2 = gen_callee_c80bf9_000d61c8(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), result3);
    state = gen_callee_d321b8_fixd6a574_000d2204(frame.f_40);
    if (state == 0)
    {
      state = gen_callee_d9b6ea_000d72c8(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), result3);
      if (state != 0)
      {
        result2 = 0xffffffff;
        result4 = 0;
        if (frame.f_38 == 0)
        {
          result2 = gen_callee_c80bf9_000d61c8(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), result3);
          entry = gen_callee_27fbcc_0009010c(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_c));
          state = entry->f_0_s32;
          if (state == 1)
          {
            state2 = entry2->f_74;
            if (((u32) entry->f_4) < state2)
            {
              if (((u32) entry->f_8) < state2)
              {
                if (((u32) entry->f_c) < state2)
                {
                  result4 = 1;
                }
                else
                {
                  label_1:
                  result2 = 0x25;

                  result4 = 1;
                }
              }
              else
              {
                label_2:
                result2 = 0x24;

                result4 = 1;
              }
            }
            else
            {
              label_3:
              result2 = 0x23;

              result4 = 1;
            }
          }
          else
            if (state == 2)
          {
            entry2 = gen_callee_202698_000d61c8(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), result3);
            handle = ((void *) entry2) + 1;
            if (((s32)(__INTPTR_TYPE__) handle) <= entry->f_4)
              goto label_3;
            if (((s32)(__INTPTR_TYPE__) handle) <= entry->f_8)
              goto label_2;
            if (((s32)(__INTPTR_TYPE__) handle) <= entry->f_c)
              goto label_1;
            result4 = 1;
          }
          else
          {
            result4 = 1;
            if (state == 4)
            {
              entry2 = 0;
              if (GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4)->f_628 != 0)
              {
                entry2 = gen_callee_f13d6f_000caf68(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x4)))) + 0x628))));
              }
              if (entry->f_4 <= ((s32)(__INTPTR_TYPE__) entry2))
                goto label_3;
              if (entry->f_8 <= ((s32)(__INTPTR_TYPE__) entry2))
                goto label_2;
              if (entry->f_c <= ((s32)(__INTPTR_TYPE__) entry2))
                goto label_1;
              result4 = 1;
            }
          }
        }
        word = 1;
        gen_callee_f95140_00113ab0(value->f_8);
        handle3 = GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4);
        handle2 = gen_callee_7c9ed5_fix80b378_000d1938(frame.f_40);
        gen_callee_027382_000d2fd4(handle3, handle2, result4, result2);
      }
    }
    else
      if (state == 1)
    {
      result2 = 0xffffffff;
      result = frame.f_38 == 0;
      if (result)
      {
        result2 = gen_callee_c80bf9_000d61c8(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), result3);
      }
      word = 1;
      gen_callee_f95140_00113ab0(value->f_8);
      handle2 = GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4);
      result4 = gen_callee_24814a_fixbfb5af_000d1938(frame.f_40);
      gen_callee_e86a74_000d2fd4(handle2, result4, result, result2);
    }
    frame.f_e0[0] = 0xd;
    offset = offset + 1;
    frame.f_d0 = (u8) frame.f_38;
    frame.f_d8 = result3;
    frame.f_d4 = result2;
    frame.f_cf = gen_callee_d9b6ea_000d72c8(GT_LOAD_P(GenObj_sg2_chunk4_00088750_ptr, value->f_4), result3);
    gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_e0);
    if ((frame.f_3c == offset) || ((object3 = (u16 *) (((u8 *) object3) + 2), word)))
    {
      return;
    }
  }
  while (1);
}
