/* GT PSP EBOOT 0x0028fcc8 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_0028fcc8(GenObj_26_d_arg0_1d1e63 *object, s32 *object2)
{
  GT_LOAD_FN(GenVfn_0028fcc8_1, GT_LOAD_P(GenVt_0028fcc8_object, object->f_0)->f_11c)(object, object2);
  if (((void *) (((void *) object) + 0x1c)) != object2)
  {
    gen_callee_00257ad8(((void *) object) + 0x1c, *object2);
  }
  object->f_14 = 0;
  object->f_18 = 1;
  return 1;
}
