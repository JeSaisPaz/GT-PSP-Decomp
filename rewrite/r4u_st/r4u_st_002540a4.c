/* GT PSP EBOOT 0x002540a4 - leaf helper */
#include "r4u_st.h"

R4uObj_002540a4_tmp2 *r4u_st_002540a4(R4uObj_002540a4_object *object, u32 value2)
{
  u32 state;
  R4uObj_002540a4_tmp2 *entry;
  state = GT_LOAD_FN(R4uVfn_002540a4_1, GT_LOAD_P(R4uVt_002540a4_object, object->f_0)->f_d8)(object);
  entry = 0;
  if ((value2 < state) && ((entry = (void *) (GT_LOAD_P(u8, object->f_1c) + value2), GT_LOAD_P(R4uObj_002540a4_tmp2, object->f_1c) == 0)))
  {
    entry = GT_LOAD_P(R4uObj_002540a4_tmp2, object->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7a0);
    }
    entry = (void *) (GT_LOAD_P(u8, entry->f_c) + value2);
  }
  return entry;
}
