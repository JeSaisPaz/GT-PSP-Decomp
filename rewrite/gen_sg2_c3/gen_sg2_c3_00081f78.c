/* GT PSP EBOOT 0x00081f78 - leaf helper */
#include "gen_sg2_c3.h"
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

void gen_sg2_c3_00081f78(GenObj_sg2_c3_arg0_dc2d18 *value, s32 value2, s32 value3, s32 value4)
{
  GenFrame_00081f78 frame;
  u32 result;
  GenObj_sg2_c3_00081f78_tmp2 *entry;
  GenObj_sg2_c3_00081f78_ptr *entry2;
  u32 result2;
  s32 idx;
  if (value2 != 0)
  {
    if (value->f_48 == 0)
    {
      if (value3 != 0)
      {
        GT_STORE_P(frame.f_34 , value);
        result = gen_callee_7a3768_003a2614(&frame.f_34);
        gen_callee_c78232_002eddc8(value2, result, value3);
      }
      if (value4 != 0)
      {
        if (GT_LOAD_P(void, value->f_48_ptr) == 0)
        {
          result2 = 0;
          if (GT_LOAD_P(GenObj_sg2_c3_00081f78_tmp2, value->f_40) != 0)
          {
            result2 = (u32) GT_LOAD_P(GenObj_sg2_c3_00081f78_tmp2, value->f_40)->f_10;
          }
        }
        else
        {
          result2 = GT_LOAD_FN(GenVfn_00081f78_1, GT_LOAD_P(GenVt_00081f78_obj1, ((GenObj_sg2_c3_00081f78_obj1 *) GT_LOAD_P(void, value->f_48_ptr))->f_0)->f_48)(((GenObj_sg2_c3_00081f78_obj1 *) GT_LOAD_P(void, value->f_48_ptr)));
        }
        frame.f_30[0] = 0;
        if (0 < ((s32) result2))
        {
          do
          {
            entry2 = (void *) GT_LOAD_P(void, value->f_48_ptr);
            idx = frame.f_30[0];
            if (entry2 != 0)
            {
              idx = GT_LOAD_FN(GenVfn_00081f78_2, GT_LOAD_P(GenVt_00081f78_ptr, entry2->f_0)->f_4c)(entry2, frame.f_30[0]);
            }
            entry = (GenObj_sg2_c3_00081f78_tmp2 *) (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c3_00081f78_tmp2, value->f_40)->f_30_ptr1)) + (idx * 0x30));
            if ((entry != 0) && ((entry->f_2e & 4) == 0))
            {
              GT_STORE_P(frame.f_38 , value);
              result = gen_callee_883b4f_003a2ba4(&frame.f_38, frame.f_30);
              gen_callee_c78232_002eddc8(value2, result, value4);
            }
            frame.f_30[0] = frame.f_30[0] + 1;
          }
          while (frame.f_30[0] < ((s32) result2));
        }
      }
    }
    else
    {
      if (value3 != 0)
      {
        GT_STORE_P(frame.f_3c , value);
        result = gen_callee_7a3768_003a2614(&frame.f_3c);
        gen_callee_c78232_002eddc8(value2, result, value3);
      }
      if (value4 != 0)
      {
        if (GT_LOAD_P(void, value->f_48_ptr) == 0)
        {
          result2 = 0;
          if (GT_LOAD_P(GenObj_sg2_c3_00081f78_tmp2, value->f_40) != 0)
          {
            result2 = (u32) GT_LOAD_P(GenObj_sg2_c3_00081f78_tmp2, value->f_40)->f_10;
          }
        }
        else
        {
          result2 = GT_LOAD_FN(GenVfn_00081f78_1, GT_LOAD_P(GenVt_00081f78_obj1, ((GenObj_sg2_c3_00081f78_obj1 *) GT_LOAD_P(void, value->f_48_ptr))->f_0)->f_48)(((GenObj_sg2_c3_00081f78_obj1 *) GT_LOAD_P(void, value->f_48_ptr)));
        }
        frame.f_30[0] = 0;
        if (0 < ((s32) result2))
        {
          do
          {
            entry2 = (void *) GT_LOAD_P(void, value->f_48_ptr);
            idx = frame.f_30[0];
            if (entry2 != 0)
            {
              idx = GT_LOAD_FN(GenVfn_00081f78_2, GT_LOAD_P(GenVt_00081f78_ptr, entry2->f_0)->f_4c)(entry2, frame.f_30[0]);
            }
            entry = (GenObj_sg2_c3_00081f78_tmp2 *) (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c3_00081f78_tmp2, value->f_40)->f_30_ptr1)) + (idx * 0x30));
            if ((entry != 0) && ((entry->f_2e & 4) == 0))
            {
              GT_STORE_P(frame.f_40 , value);
              result = gen_callee_883b4f_003a2ba4(&frame.f_40, frame.f_30);
              gen_callee_c78232_002eddc8(value2, result, value4);
            }
            frame.f_30[0] = frame.f_30[0] + 1;
          }
          while (frame.f_30[0] < ((s32) result2));
        }
      }
    }
  }
  return;
}
