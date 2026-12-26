/* GT PSP EBOOT 0x002488d8 - leaf helper */
#include "r4u_io.h"

void r4u_io_002488d8(u32 *object, s32 value2, R4uObj_002488d8_object3 *object3)
{
  u64 code;
  R4uFrame_002488d8 frame;
  s32 state;
  R4uObj_002488d8_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(R4uObj_002488d8_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    GT_LOAD_FN(R4uVfn_002488d8_1, GT_LOAD_P(R4uVt_002488d8_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    code = r4u_callee_00318e38(GT_LOAD_P(u8, frame.f_18[0]));
    r4u_callee_00259ee8(&frame.f_1c, 0, (u32) code, (u32) (code >> 32));
    if (object != (&frame.f_1c))
    {
      r4u_callee_00257ad8(object, frame.f_1c);
    }
    r4u_callee_002579ec(&frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
