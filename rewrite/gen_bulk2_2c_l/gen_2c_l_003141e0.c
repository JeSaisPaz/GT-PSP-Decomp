/* GT PSP EBOOT 0x003141e0 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_003141e0(GenObj_2c_l_arg0_3eb401 *object)
{
  s32 state;
  object->f_1874 = 0;
  gen_callee_00320d6c(object);
  GT_LOAD_FN(GenVfn_003141e0_1, GT_LOAD_P(GenVt_003141e0_object, object->f_0)->f_18)(object);   /* lw a0,4(sp): this */
  state = gen_callee_003772e4(((void *) object) + 0x1878);
  if (state == 0)
  {
    gen_callee_00321968(object);
  }
  else
    if (state == 2)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003141e0_2, GT_LOAD_P(GenVt_003141e0_object, object->f_0)->f_1c)(object, 1);
  return;
}
