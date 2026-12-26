/* GT PSP EBOOT 0x002528ec - leaf helper */
#include "r4u_st.h"

void r4u_st_002528ec(R4uObj_002528ec_value *value, s32 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  R4uObj_002528ec_ptr *entry;
  r4u_callee_00272e3c(value, gt_u32_from_ptr(object2), value3, value4, value5, value6, fvalue7, fvalue8);
  if ((*object2) != 0)
  {
    return;
  }
  entry = GT_LOAD_P(R4uObj_002528ec_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  GT_LOAD_FN(R4uVfn_002528ec_1, GT_LOAD_P(R4uVt_002528ec_ptr, entry->f_0)->f_10c)(entry, object2, value3);
  return;
}
