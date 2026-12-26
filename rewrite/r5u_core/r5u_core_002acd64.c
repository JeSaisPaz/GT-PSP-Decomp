/* GT PSP EBOOT 0x002acd64 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002acd64(R5uObj_002acd64_value *value, u8 *object2, u32 value3, R5uObj_002acd64_object4 *object4)
{
  R5uFrame_002acd64 frame;
  u16 word;
  u16 result;
  R5uObj_002acd64_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(R5uObj_002acd64_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afa78);
  }
  result = GT_LOAD_FN(R5uVfn_002acd64_1, GT_LOAD_P(R5uVt_002acd64_ptr, entry->f_0)->f_4c)(entry);
  r5u_callee_00281b1c(frame.f_20, word & result);
  if (((void *) object2) != frame.f_20)
  {
    r5u_callee_00257ad8(object2, frame.f_20[0]);
  }
  return r5u_callee_002579ec(frame.f_20);
}
