/* GT PSP EBOOT 0x0007de10 - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_0007de10(GenObj_sg2_b4_arg0_ce6e01 *value, GenObj_sg2_b4_arg1_7d52fa *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenFrame_0007de10 frame;
  void *handle;
  GenObj_sg2_b4_0007de10_ptr *entry;
  entry = GT_LOAD_P(GenObj_sg2_b4_0007de10_ptr, value->f_4c);
  if (entry != 0)
  {
    handle = (void *) GT_LOAD_FN(GenVfn_0007de10_1, GT_LOAD_P(GenVt_0007de10_ptr, entry->f_0)->f_20)(entry, object2, gt_ptr_from_u32(value3_word));
    if (handle != 0)
    {
      handle = (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007de10_ptr, value->f_4c)) + 0x28);
      gen_callee_e915d6_00096968(handle, object2, ((void *) value) + 0x54, (value->f_16ec & 3) >> 1, 1, 0, 1);
      if (value3 != '\0')
      {
        frame.f_4c = object2->f_10;
        frame.f_50 = object2->f_0;
        frame.f_2c = object2->f_24;
        frame.f_38 = object2->f_18;
        frame.f_48 = object2->f_8;
        frame.f_44 = object2->f_c;
        frame.f_28 = object2->f_28;
        frame.f_40 = 0;
        frame.f_3c = 0;
        frame.f_34 = 0;
        frame.f_30 = 0;
        frame.f_24 = 0;
        gen_callee_e915d6_00096968(handle, &frame.f_50, ((void *) value) + 0x54, (value->f_16ec & 3) >> 1, 1, 0, 1);
      }
    }
  }
  return;
}
