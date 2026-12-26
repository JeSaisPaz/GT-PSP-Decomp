/* GT PSP EBOOT 0x003dc68c - notify an optional teardown listener */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dc68c(GenObj_3d_c_arg0_810031 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  GenObj_3d_c_003dc68c_ptr *listener = GT_LOAD_P(GenObj_3d_c_003dc68c_ptr, object->f_c);
  if (listener == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003dc68c_1, GT_LOAD_P(GenVt_003dc68c_ptr, listener->f_0)->f_4)(listener, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
