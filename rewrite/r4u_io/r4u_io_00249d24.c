/* GT PSP EBOOT 0x00249d24 - leaf helper */
#include "r4u_io.h"

float r4u_io_00249d24(R4uObj_00249d24_value *value)
{
  return (float) GT_LOAD_P(R4uObjNest_00249d24_2, GT_LOAD_P(R4uObjNest_00249d24_1, value->f_8)->f_1c)->f_e;
}
