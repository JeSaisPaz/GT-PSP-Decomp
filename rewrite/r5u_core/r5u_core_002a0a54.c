/* GT PSP EBOOT 0x002a0a54 - leaf helper */
#include "r5u_core.h"

void r5u_core_002a0a54(u32 *object, s32 value2, R5uObj_002a0a54_object3 *object3)
{
  R5uFrame_002a0a54 frame;
  s32 state;
  R5uObj_002a0a54_ptr *entry;
  if (value2 == 1)
  {
    entry = GT_LOAD_P(R5uObj_002a0a54_ptr, object3->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004aecd4);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002a0a54_ptr, entry->f_0);
    }
    GT_LOAD_FN(R5uVfn_002a0a54_1, GT_LOAD_P(R5uVt_002a0a54_ptr, entry->f_0)->f_c)(&frame.f_1c, entry);
    r5u_callee_002a0748(&frame.f_18, &frame.f_1c);
    r5u_callee2_002692d4(&frame.f_14, &frame.f_18);
    if (object != (&frame.f_14))
    {
      r5u_callee_00257ad8(object, frame.f_14);
    }
    r5u_callee_002579ec(&frame.f_14);
    if (((GT_LOAD_P(u8, frame.f_18) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_18) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_18) + (-0xc), frame.f_1f);
    }
    if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
    }
  }
  return;
}
