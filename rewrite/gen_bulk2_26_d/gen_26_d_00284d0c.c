/* GT PSP EBOOT 0x00284d0c - leaf helper */
#include "gen_bulk2_26_d.h"

s32 gen_26_d_00284d0c(GenObj_26_d_arg0_cd1b09 *object, float fvalue2)
{
  s32 offset;
  GT_LOAD_FN(GenVfn_00284d0c_1, GT_LOAD_P(GenVt_00284d0c_object, object->f_0)->f_120)(object, fvalue2);
  offset = gen_callee_0030856c(((void *) object) + 0x20);
  return offset - (object->f_13c - object->f_140);
}
