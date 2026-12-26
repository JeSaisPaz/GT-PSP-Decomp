/* GT PSP EBOOT 0x0025bce8 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025bce8(R4uObj_0025bce8_value *value, u8 *object2, u32 value3, R4uObj_0025bce8_object4 *object4)
{
  R4uFrame_0025bce8 frame;
  s32 offset;
  R4uObj_0025bce8_ptr *entry;
  s32 offset2;
  (void) value3;
  entry = GT_LOAD_P(R4uObj_0025bce8_ptr, object4->f_0);
  offset2 = value->f_14;
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac0f8);
  }
  offset = GT_LOAD_FN(R4uVfn_0025bce8_1, GT_LOAD_P(R4uVt_0025bce8_ptr, entry->f_0)->f_4c)(entry);
  r4u_callee_0025ba8c(frame.f_20, offset2 + offset);
  if (((void *) object2) != frame.f_20)
  {
    r4u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r4u_callee2_002579ec(frame.f_20);
}
