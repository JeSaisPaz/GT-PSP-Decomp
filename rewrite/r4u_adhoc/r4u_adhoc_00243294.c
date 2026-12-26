/* GT PSP EBOOT 0x00243294 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_00243294(u32 *object, s32 value2, R4uObj_00243294_object3 *object3)
{
  R4uFrame_00243294 frame;
  s32 state;
  u32 result;
  R4uObj_00243294_ptr *entry;
  u32 *handle;
  if (0 < value2)
  {
    entry = GT_LOAD_P(R4uObj_00243294_ptr, object3->f_0);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aaa9c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(R4uVfn_00243294_1, GT_LOAD_P(R4uVt_00243294_ptr, entry->f_0)->f_c)(&frame.f_14, entry);
    state = r4u_callee_0031a528(GT_LOAD_P(u8, frame.f_14));
    if (state == 0)
    {
      handle = &frame.f_1c;
      r4u_callee_00272aa0(handle);
      if (object != handle)
      {
        r4u_callee_00257ad8(object, frame.f_1c);
      }
    }
    else
    {
      result = r4u_callee_0031a390(gt_ptr_from_u32(state), 0);
      handle = &frame.f_18;
      r4u_callee_00293a6c(handle, result);
      if (object != handle)
      {
        r4u_callee_00257ad8(object, frame.f_18);
      }
    }
    r4u_callee_002579ec(handle);
    if (((GT_LOAD_P(u8, frame.f_14) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_14) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_14) + (-0xc), frame.f_20);
    }
  }
  return;
}
