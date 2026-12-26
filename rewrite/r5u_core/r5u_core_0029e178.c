/* GT PSP EBOOT 0x0029e178 - leaf helper */
#include "r5u_core.h"

void *r5u_core_0029e178(void *value, R5uObj_0029e178_object2 *object2)
{
  R5uFrame_0029e178 frame;
  R5uObj_0029e178_ptr *entry;
  R5uObj_0029e178_ptr2 *entry2;
  entry2 = GT_LOAD_P(R5uObj_0029e178_ptr2, object2->f_0);
  if (entry2 == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  GT_LOAD_FN(R5uVfn_0029e178_1, GT_LOAD_P(R5uVt_0029e178_ptr2, entry2->f_0)->f_5c)(frame.f_2c, entry2);
  entry = r5u_callee_00257c20(0x18, 4);
  r5u_callee_00272acc(entry);
  GT_STORE_P(entry->f_0 , r5u_tbl_004b2b88);
  r5u_callee_0026572c(((void *) entry) + 0x14, frame.f_2c);
  GT_STORE_P(frame.f_30 , entry);
  r5u_callee_00257ab8(frame.f_28, &frame.f_30);
  r5u_callee2_00257a78(value, frame.f_28);
  r5u_callee_002579ec(frame.f_28);
  r5u_callee_00265d68(frame.f_2c);
  return value;
}
