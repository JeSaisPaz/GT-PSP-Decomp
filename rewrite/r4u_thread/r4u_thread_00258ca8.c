/* GT PSP EBOOT 0x00258ca8 - leaf helper */
#include "r4u_thread.h"

R4uObj_00258ca8_object *r4u_thread_00258ca8(R4uObj_00258ca8_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  R4uFrame_00258ca8 frame;
  frame.f_18 = value3;
  frame.f_14 = value4;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  r4u_callee_00258b28();
  GT_STORE_P(object->f_0 , r4u_arru8_00570fdc);
  r4u_callee_0029a138(frame.f_5c, object);
  r4u_callee_0029a20c(frame.f_5c, value2, &frame.f_18);
  GT_STORE_P(frame.f_5c[0] , r4u_tbl_004d08e0);
  r4u_callee_0029a848(frame.f_5c);
  return object;
}
