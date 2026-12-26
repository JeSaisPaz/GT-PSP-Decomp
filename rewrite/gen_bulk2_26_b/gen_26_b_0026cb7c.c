/* GT PSP EBOOT 0x0026cb7c - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_0026cb7c(GenObj_26_b_arg0_b955d2 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0026cb7c frame;
  GenObj_26_b_0026cb7c_ptr *entry;
  s32 state;
  u32 *handle;
  entry = GT_LOAD_P(GenObj_26_b_0026cb7c_ptr, value->f_14);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0026cb7c_1, GT_LOAD_P(GenVt_0026cb7c_ptr, entry->f_0)->f_11c)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  }
  gen_callee_00257ab8(frame.f_18, gen_arrs32_004f2ed8);
  if (((void *) (&value->f_14)) != frame.f_18)
  {
    gen_callee_00257ad8(&value->f_14, frame.f_18[0]);
  }
  gen_callee_002579ec(frame.f_18);
  GT_STORE_P(frame.f_1c , gen_arru8_00570fdc);
  gen_callee2_003815e0(((void *) value) + 0x18, &frame.f_1c);
  handle = GT_LOAD_P(void, frame.f_1c) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee3_0035c804(GT_LOAD_P(void, frame.f_1c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  return;
}
