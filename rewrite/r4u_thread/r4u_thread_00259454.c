/* GT PSP EBOOT 0x00259454 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_00259454(R4uObj_00259454_value *value)
{
  return GT_LOAD_P(R4uObjNest_00259454_1, value->f_c)->f_4;
}
