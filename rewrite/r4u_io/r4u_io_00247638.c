/* GT PSP EBOOT 0x00247638 - leaf helper */
#include "r4u_io.h"

void r4u_io_00247638(u32 *object, s32 value2, R4uObj_00247638_object3 *object3)
{
  R4uFrame_00247638 frame;
  u32 result;
  s32 state;
  R4uObj_00247638_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(R4uObj_00247638_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    GT_LOAD_FN(R4uVfn_00247638_1, GT_LOAD_P(R4uVt_00247638_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    result = r4u_callee_0030b1f4(GT_LOAD_P(u8, frame.f_18[0]));
    r4u_callee_00281b1c(&frame.f_1c, result);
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
