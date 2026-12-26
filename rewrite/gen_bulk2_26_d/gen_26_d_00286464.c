/* GT PSP EBOOT 0x00286464 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00286464(GenObj_26_d_arg0_f49eb9 *value, u8 *object2)
{
  GenFrame_00286464 frame;
  GenObj_26_d_00286464_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_d_00286464_ptr, value->f_18);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adb8c);
  }
  GT_LOAD_FN(GenVfn_00286464_1, GT_LOAD_P(GenVt_00286464_ptr, entry->f_0)->f_70)(frame.f_20, entry, ((void *) value) + 0x1c);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
