/* GT PSP EBOOT 0x00295698 - leaf helper */
#include "gen_bulk2_26_e.h"

void gen_26_e_00295698(u32 value, u32 value2, s32 value3, GenObj_26_e_arg3_2bada3 *object4)
{
  GenFrame_00295698 frame;
  u32 result;
  GenObj_26_e_00295698_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00294674(frame.f_20, value2);
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ae3cc);
    }
    entry = GT_LOAD_P(GenObj_26_e_00295698_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
    }
    result = GT_LOAD_FN(GenVfn_00295698_1, GT_LOAD_P(GenVt_00295698_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_00295680(frame.f_20[0], result);
    gen_callee2_002579ec(frame.f_20);
  }
  return;
}
