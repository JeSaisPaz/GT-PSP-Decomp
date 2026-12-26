/* GT PSP EBOOT 0x00247700 - leaf helper */
#include "r4u_io.h"

void r4u_io_00247700(u32 *object, s32 value2, R4uObj_00247700_object3 *object3)
{
  R4uFrame_00247700 frame;
  u32 result;
  s32 state;
  R4uObj_00247700_ptr *entry;
  if (1 < value2)
  {
    entry = GT_LOAD_P(R4uObj_00247700_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R4uVt_00247700_ptr, entry->f_0);
    }
    GT_LOAD_FN(R4uVfn_00247700_1, GT_LOAD_P(R4uVt_00247700_ptr, entry->f_0)->f_c)(&frame.f_18, entry);
    entry = GT_LOAD_P(R4uObj_00247700_ptr, object3->f_4);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R4uVt_00247700_ptr, entry->f_0);
    }
    GT_LOAD_FN(R4uVfn_00247700_1, GT_LOAD_P(R4uVt_00247700_ptr, entry->f_0)->f_c)(&frame.f_14, entry);
    result = r4u_callee_0030afac(GT_LOAD_P(u8, frame.f_18), GT_LOAD_P(u8, frame.f_14));
    r4u_callee_00281b1c(&frame.f_1c, result);
    if (object != (&frame.f_1c))
    {
      r4u_callee_00257ad8(object, frame.f_1c);
    }
    r4u_callee_002579ec(&frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_14) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_14) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_14) + (-0xc), frame.f_1f);
    }
    if (((GT_LOAD_P(u8, frame.f_18) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_18) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_18) + (-0xc), &frame.f_20);
    }
  }
  return;
}
