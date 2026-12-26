/* GT PSP EBOOT 0x0024012c - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0024012c(u8 *object, s32 value2, R4uObj_0024012c_object3 *object3)
{
  R4uFrame_0024012c frame;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  s32 state;
  u32 result5;
  R4uObj_0024012c_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(R4uObj_0024012c_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9d5c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result = GT_LOAD_FN(R4uVfn_0024012c_1, GT_LOAD_P(R4uVt_0024012c_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(R4uObj_0024012c_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004a9d5c);
    }
    result2 = GT_LOAD_FN(R4uVfn_0024012c_2, GT_LOAD_P(R4uVt_0024012c_ptr, entry->f_0)->f_d8)(entry);
    result3 = r4u_callee_003263b8(result2);
    result4 = r4u_callee_003275e0(result3);
    result5 = 0x3039;
    if (1 < value2)
    {
      entry = GT_LOAD_P(R4uObj_0024012c_ptr, object3->f_4);
      if (entry == 0)
      {
        r4u_callee_00257b7c(r4u_str_004a9d5c);
        state = 0;
      }
      else
      {
        (void) state;
      }
      result5 = GT_LOAD_FN(R4uVfn_0024012c_2, GT_LOAD_P(R4uVt_0024012c_ptr, entry->f_0)->f_3c)(entry);
    }
    state = r4u_callee_00326594(gt_ptr_from_u32(result4), result3,gt_ptr_from_u32(result), result2, result5);
    if (state != 0)
    {
      r4u_callee_00240d9c(frame.f_40, result4, result3, 1);
      if (((void *) object) != frame.f_40)
      {
        r4u_callee_00257ad8(object, frame.f_40[0]);
      }
      r4u_callee_002579ec(frame.f_40);
    }
  }
  return;
}
