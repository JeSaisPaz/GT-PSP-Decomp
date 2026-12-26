/* GT PSP EBOOT 0x000814dc - leaf helper */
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

u32 gen_sg2_b4_000814dc(GenObj_sg2_b4_arg0_852859 *value, GenObj_sg2_b4_arg1_dcc0bc *object2, s32 value3)
{
  GenObj_sg2_b4_000814dc_tmp *entry;
  u32 word;
  word = 0;
  if (((-1) < value3) && (value3 < value->f_7a))
  {
    entry = (void *) GT_LOAD_FN(GenVfn_000814dc_1, GT_LOAD_P(GenVt_000814dc_obj1, ((GenObj_sg2_b4_000814dc_obj1 *) GT_LOAD_P(GenObj_sg2_b4_000814dc_tmp, value->f_48))->f_0)->f_34)(GT_LOAD_P(GenObj_sg2_b4_000814dc_tmp, value->f_48), (s32) (*((s16 *) ((u8 *) (((u8 *) (((void *) value) + (value3 * 2))) + 0x7c)))), gt_ptr_from_u32(value3), 0);
    word = 1;
    object2->f_0 = GenBitsF32((u32) entry->f_30);
    object2->f_4 = GenBitsF32((u32) entry->f_34);
    object2->f_8 = GenBitsF32((u32) entry->f_38);
    object2->f_c = GenBitsF32((u32) entry->f_3c);
  }
  return word;
}
