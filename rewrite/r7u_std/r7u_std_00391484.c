/* GT PSP EBOOT 0x00391484 - leaf helper */
#include "r7u_std.h"

R7uObj_00391484_object *r7u_std_00391484(R7uObj_00391484_object *object, void *value2, R7uObj_00391484_object3 *object3)
{
  u8 *tmp;
  tmp = r7u_callee2_00331f60(value2);
  GT_STORE_P(object->f_0 , &r7u_data_005712a4);
  r7u_callee_003911fc(object, tmp + (*((s32 *) (GT_LOAD_P(void, object3->f_0) + (-0xc)))));
  r7u_callee_003912a8(object, value2, tmp);
  r7u_callee_003913b4(object, object3);
  return object;
}
