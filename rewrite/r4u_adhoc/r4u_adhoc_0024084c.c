/* GT PSP EBOOT 0x0024084c - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_0024084c(R4uObj_0024084c_value *value, R4uObj_0024084c_object2 *object2)
{
  s32 state;
  void *handle;
  void *handle2;
  R4uObj_0024084c_ptr *entry;
  entry = GT_LOAD_P(R4uObj_0024084c_ptr, object2->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004a9df4);
  }
  state = GT_LOAD_FN(R4uVfn_0024084c_1, GT_LOAD_P(R4uVt_0024084c_ptr, entry->f_0)->f_d8)(entry);
  if (state == value->f_18)
  {
    entry = GT_LOAD_P(R4uObj_0024084c_ptr, object2->f_0);
  }
  else
  {
    if ((value->f_1c != '\0') && (value->f_14 != 0))
    {
      r4u_callee2_00331254(*((u32 *) (((void *) value) + 0x14)));
    }
    GT_STORE_P(value->f_14_ptr , 0);
    if (state != 0)
    {
      handle = r4u_callee_003275e0(state);
      GT_STORE_P(value->f_14_ptr , (void *) handle);
      value->f_1c_u8 = 1;
    }
    value->f_18 = state;
    entry = GT_LOAD_P(R4uObj_0024084c_ptr, object2->f_0);
  }
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004a9df4);
    handle2 = 0;
  }
  else
  {
    (void) handle2;
  }
  handle2 = GT_LOAD_FN(R4uVfn_0024084c_2, GT_LOAD_P(R4uVt_0024084c_ptr, entry->f_0)->f_dc)(entry, 0);
  if ((handle2 == 0) || (state == 0))
  {
    return;
  }
  r4u_callee2_00375a88(GT_LOAD_P(void, value->f_14_ptr), handle2, state);
  return;
}
