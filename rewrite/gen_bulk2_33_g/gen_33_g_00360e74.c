/* GT PSP EBOOT 0x00360e74 - leaf helper */
#include "gen_bulk2_33_g.h"

s8 *gen_33_g_00360e74(GenObj_33_g_arg0_edffac *object, s8 *object2, s8 *object3)
{
  s8 result;
  s32 word;
  if (object3 <= object2)
  {
    return object3;
  }
  (void) word;
  while (1)
  {
    result = GT_LOAD_FN(GenVfn_00360e74_1, GT_LOAD_P(GenVt_00360e74_object, object->f_0)->f_10)(object, (s32) (*object2));
    *object2 = result;
    object2 = ((void *) object2) + 1;
    if (object2 == object3)
      break;
    (void) word;
  }

  return object3;
}
