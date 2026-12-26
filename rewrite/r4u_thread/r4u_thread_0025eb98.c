/* GT PSP EBOOT 0x0025eb98 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025eb98(R4uObj_0025eb98_object *object)
{
  u32 result;
  u32 result2;
  r4u_callee_00272acc(object);
  GT_STORE_P(object->f_0 , r4u_tbl_004c7980);
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  result = r4u_callee_00258b28();
  object->f_20 = result;
  object->f_28 = 0;
  object->f_2c = 0;
  object->f_24 = 0;
  object->f_30 = 0;
  object->f_34 = 0;
  object->f_38 = 0;
  result2 = r4u_callee_0026e818(0, 0, 0, 1);
  object->f_3c = result2;
  object->f_40 = 0;
  object->f_44 = 0;
  object->f_48 = 0;
  r4u_callee_00272aa0(((void *) object) + 0x4c);
  object->f_50 = 0;
  r4u_callee2_00257ab8(((void *) object) + 0x54, r4u_arrs32_004f2ed8);
  object->f_58 = r4u_u8_004fb20c;
  r4u_callee_0041eddc(&object->f_24, 10);
  return;
}
