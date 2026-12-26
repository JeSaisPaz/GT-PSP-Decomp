/* GT PSP EBOOT 0x00249e78 - leaf helper */
#include "r4u_io.h"

void r4u_io_00249e78(R4uObj_00249e78_object *object, u32 value2, u8 value3)
{
  r4u_callee_00332290(object);
  object->f_24 = value3;
  GT_STORE_P(object->f_0 , r4u_tbl_004cdef8);
  object->f_20 = value2;
  return;
}
