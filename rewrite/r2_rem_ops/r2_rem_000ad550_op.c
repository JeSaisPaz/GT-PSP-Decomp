/* GT PSP EBOOT 0x000ad550 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ad550_op(GenObj_rem_arg0_fee594 *object, GenObj_rem_arg1_7a2275 *object2)
{
  GenFrame_000ad550 frame;
  if (object != 0)
  {
    frame.f_38 = object2->f_14;
    if (GT_LOAD_P(void, object2->f_c) == 0)
    {
      frame.f_38 = object2->f_14 | 0x10;
    }
    frame.f_3c = 4;
    GT_STORE_P(frame.f_40 , gen_tbl_004bf060);
    GT_LOAD_FN(GenVfn_000ad550_1, GT_LOAD_P(GenVt_000ad550_object, object->f_0)->f_30)(object, object2->f_0, &frame.f_40, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
    frame.f_2c = object2->f_15;
    frame.f_30 = 4;
    GT_STORE_P(frame.f_34 , gen_tbl_004bf060);
    GT_LOAD_FN(GenVfn_000ad550_1, GT_LOAD_P(GenVt_000ad550_object, object->f_0)->f_30)(object, object2->f_4, &frame.f_34, 0);
  }
  return;
}
