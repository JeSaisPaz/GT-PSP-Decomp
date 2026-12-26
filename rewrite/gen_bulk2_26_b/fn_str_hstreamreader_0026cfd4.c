/* GT PSP EBOOT 0x0026cfd4 - leaf helper */
#include "gen_bulk2_26_b.h"

void fn_str_hstreamreader_0026cfd4(u32 value, u32 value2, s32 value3, GenObj_26_b_arg3_6eb1e7 *object4)
{
  GenFrame_0026cfd4 frame;
  u32 result;
  GenObj_26_b_0026cfd4_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_0026cf28(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004aca14);
    }
    entry = GT_LOAD_P(GenObj_26_b_0026cfd4_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac98c);
    }
    result = GT_LOAD_FN(GenVfn_0026cfd4_1, GT_LOAD_P(GenVt_0026cfd4_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_0026cd40(frame.f_20[0], result);
    gen_callee2_002579ec(frame.f_20);
  }
  return;
}
