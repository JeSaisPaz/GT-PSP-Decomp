/* GT PSP EBOOT 0x002ade50 - leaf helper */
#include "r5u_core.h"
#include "../include/gt_div.h"

u32 r5u_core_002ade50(R5uObj_002ade50_value *value, u8 *object2, u32 value3, R5uObj_002ade50_object4 *object4)
{
  R5uFrame_002ade50 frame;
  u8 word;
  u32 result;
  R5uObj_002ade50_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(R5uObj_002ade50_ptr, object4->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afaf0);
  }
  GT_LOAD_FN(R5uVfn_002ade50_1, GT_LOAD_P(R5uVt_002ade50_ptr, entry->f_0)->f_44)(entry);
  entry = GT_LOAD_P(R5uObj_002ade50_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afaf0);
  }
  result = GT_LOAD_FN(R5uVfn_002ade50_1, GT_LOAD_P(R5uVt_002ade50_ptr, entry->f_0)->f_44)(entry);
  r5u_callee_00281b1c(frame.f_30, gt_urem((u32) word, result));
  if (((void *) object2) != frame.f_30)
  {
    r5u_callee_00257ad8(object2, frame.f_30[0]);
  }
  return r5u_callee_002579ec(frame.f_30);
}
