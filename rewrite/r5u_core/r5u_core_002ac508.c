/* GT PSP EBOOT 0x002ac508 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002ac508(R5uObj_002ac508_value *value, u8 *object2, u32 value3, R5uObj_002ac508_object4 *object4)
{
  R5uFrame_002ac508 frame;
  u16 word;
  s32 offset;
  R5uObj_002ac508_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(R5uObj_002ac508_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afa78);
  }
  offset = GT_LOAD_FN(R5uVfn_002ac508_1, GT_LOAD_P(R5uVt_002ac508_ptr, entry->f_0)->f_48)(entry);
  r5u_callee_00281b1c(frame.f_20, ((u32) word) - offset);
  if (((void *) object2) != frame.f_20)
  {
    r5u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r5u_callee_002579ec(frame.f_20);
}
