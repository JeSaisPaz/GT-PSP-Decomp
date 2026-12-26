/* GT PSP EBOOT 0x00294f80 - leaf helper */
#include "gen_bulk2_26_e.h"

void gen_26_e_00294f80(u32 value, u32 value2, s32 value3, GenObj_26_e_arg3_f43837 *object4)
{
  GenFrame_00294f80 frame;
  u32 result;
  u32 result2;
  GenObj_26_e_00294f80_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    gen_callee_00294674(frame.f_30, value2);
    if (frame.f_30[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ae3cc);
    }
    entry = GT_LOAD_P(GenObj_26_e_00294f80_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
    }
    result = GT_LOAD_FN(GenVfn_00294f80_1, GT_LOAD_P(GenVt_00294f80_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_26_e_00294f80_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
    }
    result2 = GT_LOAD_FN(GenVfn_00294f80_1, GT_LOAD_P(GenVt_00294f80_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_00294e14(frame.f_30[0], result, result2);
    gen_callee2_002579ec(frame.f_30);
  }
  return;
}
