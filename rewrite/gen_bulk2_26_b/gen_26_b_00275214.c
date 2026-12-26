/* GT PSP EBOOT 0x00275214 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_00275214(u8 *object, GenObj_26_b_arg1_7f1023 *object2)
{
  GenFrame_00275214 frame;
  GenObj_26_b_00275214_ptr *entry;
  u64 code;
  entry = GT_LOAD_P(GenObj_26_b_00275214_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ace38);
  }
  code = GT_LOAD_FN(GenVfn_00275214_1, GT_LOAD_P(GenVt_00275214_ptr, entry->f_0)->f_58)(entry);
  gen_callee_00287098(frame.f_20, 0, (u32) code, (u32) (code >> 32));
  if (((void *) object) != frame.f_20)
  {
    gen_callee_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
