/* GT PSP EBOOT 0x002ae1dc - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002ae1dc(R5uObj_002ae1dc_value *value, u8 *object2, u32 value3, R5uObj_002ae1dc_object4 *object4)
{
  R5uFrame_002ae1dc frame;
  u8 state;
  u32 state2;
  R5uObj_002ae1dc_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(R5uObj_002ae1dc_ptr, object4->f_0);
  state = value->f_14;
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afaf0);
  }
  state2 = GT_LOAD_FN(R5uVfn_002ae1dc_1, GT_LOAD_P(R5uVt_002ae1dc_ptr, entry->f_0)->f_44)(entry);
  r5u_callee_00293a6c(frame.f_20, state < state2);
  if (((void *) object2) != frame.f_20)
  {
    r5u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r5u_callee_002579ec(frame.f_20);
}
