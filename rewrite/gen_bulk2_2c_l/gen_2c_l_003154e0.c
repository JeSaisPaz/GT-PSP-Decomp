/* GT PSP EBOOT 0x003154e0 - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_arg0_de335a *gen_2c_l_003154e0(GenObj_2c_l_arg0_de335a *object, u32 value2, u32 value3, GenObj_2c_l_arg3_af2487 *object4, u32 value5)
{
  (void) value2;
  if (object4 == 0)
  {
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  else
  {
    GT_LOAD_FN(GenVfn_003154e0_1, GT_LOAD_P(GenVt_003154e0_object4, object4->f_0)->f_14)(object, object4, value3, value5, gt_ptr_from_u32(value5));
  }
  return object;
}
