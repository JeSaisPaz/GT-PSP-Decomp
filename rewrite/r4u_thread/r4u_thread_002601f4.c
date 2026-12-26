/* GT PSP EBOOT 0x002601f4 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_002601f4(R4uObj_002601f4_value *value, R4uObj_002601f4_object2 *object2, u32 value3, u32 value4)
{
  R4uFrame_002601f4 frame;
  R4uObj_002601f4_ptr *entry;
  r4u_callee_0025d5d4(value, 1);
  GT_STORE_P(frame.f_30 , value);
  r4u_callee3_00257ab8(frame.f_2c, &frame.f_30);
  entry = GT_LOAD_P(R4uObj_002601f4_ptr, object2->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac284);
  }
  GT_LOAD_FN(R4uVfn_002601f4_1, GT_LOAD_P(R4uVt_002601f4_ptr, entry->f_0)->f_d0)(entry, frame.f_2c, value3, value4);
  r4u_callee2_0025ff1c(value, 0);
  if (value->f_50 == 1)
  {
    r4u_callee2_0025d58c(value);
    r4u_callee_0025d5d4(value, 0);
  }
  r4u_callee2_002579ec(frame.f_2c);
  return;
}
