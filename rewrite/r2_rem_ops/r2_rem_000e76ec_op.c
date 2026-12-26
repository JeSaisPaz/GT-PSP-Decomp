/* GT PSP EBOOT 0x000e76ec - virtual call through slot 0xe4 */
#include "r2_rem_ops.h"

u32 r2_rem_000e76ec_op(GenPtr_000e76ec *value)
{
  GenObj_000e76ec *object = GT_LOAD_P(GenObj_000e76ec, value->f_538);

  return GT_LOAD_FN(GenVfn_000e76ec_1, GT_LOAD_P(GenVt_000e76ec, object->f_0)->f_e4)(object);
}
