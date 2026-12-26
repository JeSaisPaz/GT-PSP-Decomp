/* GT PSP EBOOT 0x00240c28 - leaf helper */
#include "r4u_adhoc.h"

R4uObj_00240c28_object *r4u_adhoc_00240c28(R4uObj_00240c28_object *object, R4uObj_00240c28_value2 *value2)
{
  R4uFrame_00240c28 frame;
  if (value2->f_14 == 0)
  {
    GT_STORE_P(object->f_0 , r4u_arru8_00570fdc);
  }
  else
  {
    r4u_callee_003fcad4(object, value2->f_14, value2->f_18, frame.f_20);
  }
  return object;
}
