/* GT PSP EBOOT 0x002578ec - leaf helper */
#include "r4u_st.h"

void *r4u_st_002578ec(void *value, R4uObj_002578ec_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  R4uFrame_002578ec frame;
  u32 result;
  result = GT_LOAD_FN(R4uVfn_002578ec_1, GT_LOAD_P(R4uVt_002578ec_object2, object2->f_0)->f_10)(object2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  r4u_callee3_00381eb8(value, result, frame.f_20);
  return value;
}
