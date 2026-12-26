/* GT PSP EBOOT 0x0042e8b4 - leaf helper */
#include "r8u_t17.h"

u32 r8u_t17_0042e8b4(GenObj_t17_arg0_1db263 *value, GenObj_t17_arg1_9dafa6 *value2, u8 *object3)
{
  GenFrame_0042e8b4 frame;
  GenObj_t17_0042e8b4_ptr *entry;
  u32 result;
  u32 result2;
  gen_callee_002910d0(frame.f_30, 0, value->f_8, 0x10);
  entry = GT_LOAD_P(GenObj_t17_0042e8b4_ptr, value2->f_4);
  result2 = value->f_8;
  result = GT_LOAD_P(GenObj_t17_GenObjNest_0042e8b4_1, frame.f_30[0])->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b0);
  }
  GT_LOAD_FN(GenVfn_0042e8b4_1, GT_LOAD_P(GenVt_0042e8b4_ptr, entry->f_0)->f_110)(entry, result, result2);
  if (((void *) ((void *) object3)) != frame.f_30)
  {
    gen_callee_00257ad8(object3, GT_LOAD_P(GenObj_t17_GenObjNest_0042e8b4_1, frame.f_30[0]));
  }
  return gen_callee_002579ec(frame.f_30);
}
