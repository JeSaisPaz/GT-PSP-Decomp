/* GT PSP EBOOT 0x00088534 - leaf helper */
#include "gen_sg2_c4.h"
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

u32 gen_sg2_c4_00088534(GenObj_sg2_c4_arg0_61ea4e *value, void *value2, u32 value3, u32 value4)
{
  GenFrame_00088534 frame;
  s32 state;
  GenObj_sg2_c4_00088534_ptr *entry;
  s32 state2;
  u32 state3;
  void *handle;
  u32 result;
  GenFp_00088534_ptr2 word;
  s32 offset;
  float fvalue;
  float fvalue2;
  u64 result2;
  state = gen_callee_7de2b6_000d5f80(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_00088534_1, value->f_4));
  if (0 < state)
  {
    handle = GT_LOAD_P(GenObj_sg2_c4_GenObjNest_00088534_1, value->f_4);
    offset = 0;
    while (1)
    {
      entry = gen_callee_dad83b_000d6588(handle, offset);
      if (entry != 0)
      {
        result = GT_LOAD_P(GenObj_sg2_c4_GenObjNest_00088534_1, value->f_4)->f_620;
        handle = gen_callee_baf16c_000d2358(value2);
        state2 = gen_callee_d4fb6d_000ceb10(result, handle);
        if (state2 != 0)
        {
          word = GT_LOAD_FN(GenFp_00088534_ptr2, GT_LOAD_P(GenVt_00088534_ptr, entry->f_0)->f_20);
          result2 = gen_callee_7c902f_000d5c70(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_00088534_1, value->f_4));
          result2 = ((((u64) value4) << 32) | value3) - result2;
          (*word)(entry, 0, (u32) result2, (u32) (result2 >> 32));
        }
      }
      if (state == (offset + 1))
        break;
      handle = GT_LOAD_P(GenObj_sg2_c4_GenObjNest_00088534_1, value->f_4);
      offset = offset + 1;
    }

  }
  result = GT_LOAD_P(GenObj_sg2_c4_GenObjNest_00088534_1, value->f_4)->f_620;
  handle = gen_callee_baf16c_000d2358(value2);
  state = gen_callee_916bf0_000ceaec(result, handle);
  if (state == 0)
  {
    handle = (void *) GT_LOAD_P(void, value->f_18_ptr);
  }
  else
  {
    state3 = gen_callee_2c0eed_000d1e70(value2);
    if (state3 < 3000)
    {
      handle = (void *) GT_LOAD_P(void, value->f_18_ptr);
    }
    else
    {
      result2 = gen_callee_7c902f_000d5c70(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_00088534_1, value->f_4));
      handle = (void *)(__INTPTR_TYPE__) ((u32) (result2 >> 0x20));
      state3 = (u32) result2;
      result = value->f_18;
      state = gen_callee_a50277_0036ae4c(value3, value4, 0, 0);
      if (state < 1)
      {
        fvalue = (float) gen_callee_faa939_0036af68(((value3 & 1) | (value4 << 0x1f)) | (value3 >> 1), value4 >> 1);
        fvalue = GenAddF(fvalue, fvalue);
      }
      else
      {
        fvalue = (float) gen_callee_faa939_0036af68(value3, value4);
      }
      state = gen_callee_10a24d_0036ae4c(state3, handle, 0, 0);
      if (state < 1)
      {
        fvalue2 = (float) gen_callee_faa939_0036af68((state3 & 1) | ((u32) (result2 >> 1)), (s32) ((result2 >> 1) >> 0x20));
        fvalue2 = GenAddF(fvalue2, fvalue2);
      }
      else
      {
        fvalue2 = (float) gen_callee_e1f792_0036af68(state3, handle);
      }
      gen_callee_0acfba_0008f69c(GenDivF(fvalue, 1000.0f), GenDivF(fvalue2, 1000.0f), result);
      handle = (void *) GT_LOAD_P(void, value->f_18_ptr);
    }
  }
  frame.f_e0[0] = 6;
  frame.f_d8 = value3;
  return gen_callee_35bbb8_0008f6a4(handle, frame.f_e0);
}
