/* GT PSP EBOOT 0x002b03b4 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b03b4(u32 *object, u32 value2, s32 value3, R5uObj_002b03b4_object4 *object4)
{
  R5uFrame_002b03b4 frame;
  u32 result;
  s32 state;
  R5uObj_002b03b4_ptr *entry;
  (void) value2;
  if (value3 == 1)
  {
    r5u_callee_002affc0(&frame.f_24, gt_ptr_from_u32(value2));
    if (frame.f_24 == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afd40);
      entry = GT_LOAD_P(R5uObj_002b03b4_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R5uObj_002b03b4_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afd0c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002b03b4_ptr, entry->f_0);
    }
    GT_LOAD_FN(R5uVfn_002b03b4_1, GT_LOAD_P(R5uVt_002b03b4_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    result = r5u_callee_002afe04(frame.f_24, &frame.f_2c);
    r5u_callee_00293a6c(&frame.f_28, result);
    if (object != (&frame.f_28))
    {
      r5u_callee_00257ad8(object, frame.f_28);
    }
    r5u_callee_002579ec(&frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
    r5u_callee2_002579ec(&frame.f_24);
  }
  return;
}
