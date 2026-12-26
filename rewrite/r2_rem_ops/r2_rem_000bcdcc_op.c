/* GT PSP EBOOT 0x000bcdcc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r2_rem_000bcdcc_op(float fvalue, float fvalue2, GenObj_rem_arg2_df9f57 *value3, s32 value4, s32 value5, s32 value6)
{
  GenFrame_000bcdcc frame;
  u8 result;
  u8 result2;
  u8 state;
  s32 state2;
  float *handle;
  void *handle2;
  GenObj_rem_000bcdcc_tmp3 *entry;
  float fvalue3;
  entry = GT_LOAD_P(GenObj_rem_000bcdcc_tmp3, value3->f_24);
  state = entry->f_f;
  if (state == '\x01')
  {
    if (fvalue < fvalue2)
    {
      if (GT_LOAD_P(GenObj_rem_000bcdcc_tmp3, value3->f_8)->f_6c4 <= 0.8333334f)
      {
        state = '\x02';
      }
      else
      {
        state = '\0';
      }
    }
    else
      if (value6 != 0)
    {
      state = '\x02';
    }
  }
  else
    if (state == '\x02')
  {
    if ((0.6981317f <= fvalue) || (GT_LOAD_P(GenObj_rem_000bcdcc_tmp3, value3->f_8)->f_6c4 <= 8.333334f))
    {
      if (value5 != 0)
      {
        state2 = GT_LOAD_FN(GenVfn_000bcdcc_1, GT_LOAD_P(GenVt_000bcdcc_obj1, ((GenObj_rem_000bcdcc_obj1 *) GT_LOAD_P(void, value3->f_1c))->f_0)->f_18)(GT_LOAD_P(void, value3->f_1c), entry->f_10, gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue, fvalue2);
        if (state2 == 0)
        {
          entry = GT_LOAD_P(GenObj_rem_000bcdcc_tmp3, value3->f_8);
        }
        else
        {
          handle2 = GT_LOAD_P(void, value3->f_1c);
          result = entry->f_11;
          result2 = entry->f_10;
          handle = gen_callee_6e8e86_000db13c(value3->f_c, value3->f_10);
          frame.f_3c[0] = (float) gen_callee_413c8c_000b80c4(*handle, handle2, result2, result, 0);
          frame.f_40 = GT_LOAD_P(GenObj_rem_000bcdcc_tmp3, value3->f_8)->f_704;
          frame.f_3c[0] = (float) gen_callee_f0b7fc_0013860c(frame.f_3c, &frame.f_40);
          if (frame.f_3c[0] < 0.0f)
          {
            frame.f_3c[0] = GenNegF(frame.f_3c[0]);
          }
          if (1.0471976f < frame.f_3c[0])
          {
            return 1;
          }
          entry = GT_LOAD_P(GenObj_rem_000bcdcc_tmp3, value3->f_8);
        }
        if ((0.2777778f <= entry->f_6c4) || (entry->f_6c4 <= (-0.2777778f)))
        {
          if (value4 == 0)
          {
            if (1.0471976f < fvalue)
            {
              state = '\x01';
            }
          }
          else
          {
            state = '\x01';
          }
        }
        else
        {
          state = '\x01';
        }
      }
    }
    else
    {
      state = '\0';
    }
  }
  else
    if (fvalue < fvalue2)
  {
    if (value4 == 0)
    {
      if (((value5 == 0) || ((fvalue3 = GT_LOAD_P(GenObj_rem_000bcdcc_tmp3, value3->f_8)->f_6c4, 0.2777778f <= fvalue3))) || (fvalue3 <= (-0.2777778f)))
      {
        if ((value6 != 0) && (0.7853982f < fvalue))
        {
          state = '\x02';
        }
      }
      else
      {
        state = '\x01';
      }
    }
    else
    {
      state = '\x01';
    }
  }
  else
  {
    state = '\x02';
  }
  return state;
}
