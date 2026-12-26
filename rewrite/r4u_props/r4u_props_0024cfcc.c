/* GT PSP EBOOT 0x0024cfcc - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024cfcc(R4uObj_0024cfcc_object *object)
{
  r4u_callee_003304e0(r4u_arru8_004f2d34);
  if (object->f_0 != 0)
  {
    sceFontFlush(object->f_0);
  }
  if (object->f_4 != 0)
  {
    sceFontFlush(object->f_4);
  }
  return r4u_callee_0033057c(r4u_arru8_004f2d34);
}
