/* GT PSP EBOOT 0x002b497c - leaf helper */
#include "r5_up91.h"

void r5_up91_002b497c(GenObj_up91_arg1_ed89fc *object2, u32 value2, u8 value3, float value4)
{
  GenObj_up91_002b497c_tmp *entry;
  (void) value2;
  entry = GT_LOAD_P(GenObj_up91_002b497c_tmp, object2->f_0);
  entry->f_248 = value3;
  entry->f_240 = value4;
  return;
}
