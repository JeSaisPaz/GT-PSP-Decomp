/* GT PSP EBOOT 0x00085d4c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00085d4c(GenObj_front_08_arg0_0eb225 *object, u8 *value2)
{
  GenObj_front_08_00085d4c_tmp *entry;
  u32 *handle;
  object = GT_LOAD_P(GenObj_front_08_arg0_0eb225, object->f_0);
  entry = GT_LOAD_P(GenObj_front_08_00085d4c_tmp, object->f_4);
  GT_STORE_P(object->f_4_ptr1 , (void *) value2);
  if (entry == 0)
  {
    GT_STORE_P(object->f_0_ptr1 , (void *) value2);
  }
  else
  {
    GT_STORE_P(entry->f_4 , value2);
  }
  handle = (void *) (value2 + 4);
  if (value2 == 0)
  {
    handle = 0;
  }
  *handle = 0;
  object->f_8 = object->f_8 + 1;
  return;
}
