/* GT PSP EBOOT 0x00246aa4 - leaf helper */
#include "r4u_io.h"

void r4u_io_00246aa4(u32 *object, s32 value2, R4uObj_00246aa4_object3 *object3)
{
  R4uFrame_00246aa4 frame;
  s32 state;
  R4uObj_00246aa4_ptr *entry;
  r4u_callee2_00381eb8(&frame.f_24, r4u_arru8_004aafd4, frame.f_2e);
  if (0 < value2)
  {
    entry = GT_LOAD_P(R4uObj_00246aa4_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(R4uVt_00246aa4_ptr, entry->f_0);
    }
    GT_LOAD_FN(R4uVfn_00246aa4_1, GT_LOAD_P(R4uVt_00246aa4_ptr, entry->f_0)->f_c)(&frame.f_28, entry);
    r4u_callee_003815e0(&frame.f_24, &frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), &frame.f_2f);
    }
  }
  r4u_callee_0027f160(&frame.f_2c, r4u_callee_0030d080(GT_LOAD_P(u8, frame.f_24)));
  if (object != (&frame.f_2c))
  {
    r4u_callee_00257ad8(object, frame.f_2c);
  }
  r4u_callee_002579ec(&frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), &frame.f_30);
  }
  return;
}
