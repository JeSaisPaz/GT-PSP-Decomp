/* GT PSP EBOOT 0x00094ab4 - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_00094ab4(GenObj_sg2_b5_arg0_dbd402 *value)
{
  s32 offset;
  s32 offset2;
  s32 state;
  u32 result;
  void *handle;
  GenObj_sg2_b5_00094ab4_ptr *entry;
  void *handle2;
  offset = gen_callee_7f2c3c_000ad330();
  if (offset != 0)
  {
    entry = GT_LOAD_P(GenObj_sg2_b5_00094ab4_ptr, value->f_40);
    offset = 0;
    while (1)
    {
      offset2 = GT_LOAD_FN(GenVfn_00094ab4_2, GT_LOAD_P(GenVt_00094ab4_ptr, entry->f_0)->f_1c)(entry, offset);
      if (offset2 != 0)
      {
        gen_callee_3c6ae9_00094744(value->f_34, GT_LOAD_P(GenObj_sg2_b5_00094ab4_ptr, value->f_40), offset);
      }
      if ((offset + 1) == 4)
        break;
      entry = GT_LOAD_P(GenObj_sg2_b5_00094ab4_ptr, value->f_40);
      offset = offset + 1;
    }

  }
  offset = 0;
  GT_LOAD_FN(GenVfn_00094ab4_1, GT_LOAD_P(GenVt_00094ab4_obj1, ((GenObj_sg2_b5_00094ab4_obj1 *) GT_LOAD_P(GenObj_sg2_b5_00094ab4_ptr, value->f_40))->f_0)->f_18)(((GenObj_sg2_b5_00094ab4_obj1 *) GT_LOAD_P(GenObj_sg2_b5_00094ab4_ptr, value->f_40)));
  do
  {
    offset2 = 0;
    do
    {
      state = gen_callee_281361_000f4cc0(value, offset, offset2);
      offset2 = offset2 + 1;
      if (state != 0)
      {
        gen_callee_07afd8_00094eb0(state);
      }
    }
    while (offset2 != 2);
    offset = offset + 1;
  }
  while (offset != 4);
  offset = 0;
  do
  {
    offset2 = gen_callee_c438d9_000f4d58(value, offset);
    if ((offset2 != 0) && ((state = gen_callee_2ec87a_000937d4(offset2 + 0x20), state == 1)))
    {
      result = gen_callee_c7f693_0009454c(value, offset);
      handle2 = GT_LOAD_P(GenObj_sg2_b5_00094ab4_ptr, value->f_40);
      handle = gen_callee_ef98c1_000930e0(offset2 + 0x20);
      gen_callee_810f9c_000944e4(handle2, offset, handle, result);
    }
    offset = offset + 1;
  }
  while (offset != 4);
  return;
}
