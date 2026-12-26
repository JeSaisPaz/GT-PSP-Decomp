/* GT PSP EBOOT 0x002924a0 - leaf helper */
#include "gen_bulk2_26_e.h"
#include "../include/gt_div.h"

u32 gen_26_e_002924a0(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_929aa6 *object4)
{
  GenFrame_002924a0 frame;
  s8 word;
  s32 result;
  GenObj_26_e_002924a0_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_e_002924a0_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  GT_LOAD_FN(GenVfn_002924a0_1, GT_LOAD_P(GenVt_002924a0_ptr, entry->f_0)->f_34)(entry);
  entry = GT_LOAD_P(GenObj_26_e_002924a0_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  result = GT_LOAD_FN(GenVfn_002924a0_1, GT_LOAD_P(GenVt_002924a0_ptr, entry->f_0)->f_34)(entry);
  gen_callee_00281b1c(frame.f_30, gt_sdiv((s32) word, result));
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
