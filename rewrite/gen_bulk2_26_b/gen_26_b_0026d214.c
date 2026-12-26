/* GT PSP EBOOT 0x0026d214 - leaf helper */
#include "gen_bulk2_26_b.h"

void *gen_26_b_0026d214(GenObj_26_b_arg0_b596ae *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0026d214 frame;
  GenObj_26_b_0026d214_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_0026d214_ptr, value->f_14);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0026d214_1, GT_LOAD_P(GenVt_0026d214_ptr, entry->f_0)->f_11c)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  }
  gen_callee_00257ab8(frame.f_20, gen_arrs32_004f2ed8);
  if (((void *) (&value->f_14)) != frame.f_20)
  {
    gen_callee_00257ad8(&value->f_14, frame.f_20[0]);
  }
  gen_callee_002579ec(frame.f_20);
  return gt_ptr_from_u32(gen_callee_00420a70(&value->f_18, value->f_18, value->f_1c));
}
