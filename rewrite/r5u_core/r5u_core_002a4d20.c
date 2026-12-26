/* GT PSP EBOOT 0x002a4d20 - leaf helper */
#include "r5u_core.h"

void r5u_core_002a4d20(u32 *object, s32 value2, R5uObj_002a4d20_object3 *object3)
{
  R5uFrame_002a4d20 frame;
  s32 state;
  R5uObj_002a4d20_ptr *entry;
  if (value2 == 2)
  {
    entry = GT_LOAD_P(R5uObj_002a4d20_ptr, object3->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004aef34);
    }
    GT_LOAD_FN(R5uVfn_002a4d20_1, GT_LOAD_P(R5uVt_002a4d20_ptr, entry->f_0)->f_c)(frame.f_28, entry);
    r5u_callee_002a4168(&frame.f_2c, frame.f_28, ((void *) object3) + 4);
    if (object != (&frame.f_2c))
    {
      r5u_callee_00257ad8(object, frame.f_2c);
    }
    r5u_callee_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
    }
  }
  return;
}
