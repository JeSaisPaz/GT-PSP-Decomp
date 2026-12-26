/* GT PSP EBOOT 0x00242f64 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00242f64(u32 *object, s32 value2, R4uObj_00242f64_object3 *object3)
{
  R4uFrame_00242f64 frame;
  s32 state;
  R4uObj_00242f64_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(R4uObj_00242f64_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aaa9c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(R4uVfn_00242f64_1, GT_LOAD_P(R4uVt_00242f64_ptr, entry->f_0)->f_c)(frame.f_20, entry);
    state = r4u_callee_0031a528(GT_LOAD_P(u8, frame.f_20[0]));
    if (state == 0)
    {
      r4u_callee_00272aa0(&frame.f_2c);
      if (object != (&frame.f_2c))
      {
        r4u_callee_00257ad8(object, frame.f_2c);
      }
      r4u_callee_002579ec(&frame.f_2c);
    }
    else
    {
      r4u_callee2_00381eb8(&frame.f_28, state, frame.f_2e);
      r4u_callee_002692d4(&frame.f_24, &frame.f_28);
      if (object != (&frame.f_24))
      {
        r4u_callee_00257ad8(object, frame.f_24);
      }
      r4u_callee_002579ec(&frame.f_24);
      if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state < 1)))
      {
        r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), &frame.f_2f);
      }
    }
    if (((GT_LOAD_P(u8, frame.f_20[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_20[0]) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_20[0]) + (-0xc), &frame.f_30);
    }
  }
  return;
}
