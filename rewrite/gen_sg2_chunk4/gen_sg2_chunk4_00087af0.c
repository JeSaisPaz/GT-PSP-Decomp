/* GT PSP EBOOT 0x00087af0 - leaf helper */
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

void gen_sg2_chunk4_00087af0(GenObj_sg2_chunk4_arg0_139ca0 *value, s32 value2, void *value3)
{
  u32 result;
  GenObj_sg2_chunk4_00087af0_tmp2 *handle;
  GenObj_sg2_chunk4_00087af0_tmp2 *entry;
  if (value->f_1c != 1)
  {
    return;
  }
  if (((s32)(__INTPTR_TYPE__) value3) < 0)
  {
    gen_callee_a2281b_000d6964(value->f_4, value2);
    return;
  }
  if (((u32)(__INTPTR_TYPE__) value3) == ((u32) value2))
  {
    gen_callee_65044b_0008de08(GT_LOAD_P(s32, value->f_14), 0);
    return;
  }
  gen_callee_65044b_0008de08(GT_LOAD_P(s32, value->f_14), 1);
  gen_callee_06daea_0008e678(GT_LOAD_P(s32, value->f_14));
  result = gen_callee_90ed84_0008d644(GT_LOAD_P(s32, value->f_14));
  entry = gen_callee_576e17_0008d488(result);
  if (((s32)(__INTPTR_TYPE__) entry) < 0)
  {
    entry = gen_callee_38dccd_0008d624(GT_LOAD_P(s32, value->f_14), entry);
    if (((u32)(__INTPTR_TYPE__) entry) == 0)
    {
      return;
    }
    entry = gen_callee_0cd8fb_000d6788(value->f_4, value2);
    if (entry->f_14 < 1)
    {
      return;
    }
    entry = gen_callee_aec739_0008d5a8(GT_LOAD_P(s32, value->f_14));
    if (((u32)(__INTPTR_TYPE__) entry) == 0)
    {
      return;
    }
    result = value->f_4;
  }
  else
  {
    result = value->f_4;
    value3 = entry;
  }
  gen_callee_4edece_000d68dc(result, value3);
  return;
}
