/* GT PSP EBOOT 0x002a175c - leaf helper */
#include "r5u_core.h"

void r5u_core_002a175c(u32 *object, s32 value2, R5uObj_002a175c_object3 *object3)
{
  R5uFrame_002a175c frame;
  s32 state;
  R5uObj_002a175c_ptr *entry;
  if (value2 == 2)
  {
    entry = GT_LOAD_P(R5uObj_002a175c_ptr, object3->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004aecd4);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002a175c_ptr, entry->f_0);
    }
    GT_LOAD_FN(R5uVfn_002a175c_1, GT_LOAD_P(R5uVt_002a175c_ptr, entry->f_0)->f_c)(&frame.f_34, entry);
    entry = GT_LOAD_P(R5uObj_002a175c_ptr, object3->f_4);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004aecd4);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R5uVt_002a175c_ptr, entry->f_0);
    }
    GT_LOAD_FN(R5uVfn_002a175c_1, GT_LOAD_P(R5uVt_002a175c_ptr, entry->f_0)->f_c)(frame.f_30, entry);
    r5u_callee_002a153c(&frame.f_3c, &frame.f_34, frame.f_30);
    r5u_callee2_002692d4(&frame.f_38, &frame.f_3c);
    if (object != (&frame.f_38))
    {
      r5u_callee_00257ad8(object, frame.f_38);
    }
    r5u_callee_002579ec(&frame.f_38);
    if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), frame.f_3e);
    }
    if (((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), &frame.f_3f);
    }
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
    }
  }
  return;
}
