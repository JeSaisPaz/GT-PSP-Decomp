/* GT PSP EBOOT 0x00293e4c - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_00293e4c(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_3a82f7 *object4)
{
  GenFrame_00293e4c frame;
  s32 state;
  u32 result;
  GenObj_26_e_00293e4c_ptr *entry;
  (void) value3;
  if (value->f_14 == '\0')
  {
    entry = GT_LOAD_P(GenObj_26_e_00293e4c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae298);
    }
    state = GT_LOAD_FN(GenVfn_00293e4c_1, GT_LOAD_P(GenVt_00293e4c_ptr, entry->f_0)->f_30)(entry);
    result = 0;
    if (state == 0)
      goto label_1;
  }
  result = 1;
  label_1:
  gen_callee2_00293a6c(frame.f_20, result);

  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
