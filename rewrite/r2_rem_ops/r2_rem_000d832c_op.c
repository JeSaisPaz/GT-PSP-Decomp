/* GT PSP EBOOT 0x000d832c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r2_rem_000d832c_op(GenObj_rem_arg0_4958bf *value, u32 value2_word, u32 value3_word)
{
  u8 value2 = (u8) value2_word;
  u8 value3 = (u8) value3_word;
  GenObj_rem_000d832c_tmp *entry;
  u32 result;
  u32 result2;
  u64 result3;
  if ((value2 != '\0') && ((entry = (void *) GT_LOAD_P(void, value->f_640_ptr), entry != 0)))
  {
    while (entry = gen_callee_2e47b5_000e0aa8(entry), entry == 0)
    {
      entry = gen_callee_a230af_000e0a20(GT_LOAD_P(void, value->f_640_ptr));
      if (entry == 0)
      {
        result2 = value->f_640;
        result = GT_LOAD_FN(GenVfn_000d832c_1, GT_LOAD_P(GenVt_000d832c_obj1, ((GenObj_rem_000d832c_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_70)(((GenObj_rem_000d832c_obj1 *) GT_LOAD_P(void, value->f_148)));
        gen_callee_6a8e89_000e09d0(result2, result);
        value->f_5bc = 0;
        return 0;
      }
      entry = gen_callee_dfae8c_00316844();
      if (entry != 0)
      {
        return 0;
      }
      gen_callee_1bd57e_0032a2b8(1000);
      entry = (void *) GT_LOAD_P(void, value->f_640_ptr);
    }

    entry = GT_LOAD_P(GenObj_rem_000d832c_tmp, value->f_130);
    result3 = gen_callee_7c902f_000d5c70(value);
    entry->f_48 = result3;
    if (value3 == '\0')
    {
      if (GT_LOAD_P(GenObj_rem_000d832c_tmp, value->f_130)->f_0 == 0xff)
      {
        do
        {
          entry = gen_callee_a230af_000e0a20(GT_LOAD_P(void, value->f_640_ptr));
          if (entry == 0)
          {
            return 0;
          }
          entry = gen_callee_dfae8c_00316844();
          if (entry != 0)
          {
            return 0;
          }
          gen_callee_1bd57e_0032a2b8(1000);
        }
        while (GT_LOAD_P(GenObj_rem_000d832c_tmp, value->f_130)->f_0 == 0xff);
        result = value->f_640;
      }
      else
      {
        result = value->f_640;
      }
    }
    else
    {
      result = value->f_640;
    }
    result3 = gen_callee_7b34bd_000d1e80(((void *) value) + 4);
    gen_callee_3edf81_000e2a9c(result, 0, (u32) result3, (u32) (result3 >> 32));
    value->f_5b5 = 1;
  }
  return 1;
}
