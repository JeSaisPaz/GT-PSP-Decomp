/* GT PSP EBOOT 0x0008443c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008443c(GenObj_front_08_arg0_a31912 *object, u32 value2, u32 value3, u32 value4)
{
  GenObj_front_08_0008443c_ptr *entry;
  s32 offset;
  gen_callee_9583e5_0008432c(object, value2, value3, value4);
  GT_STORE_P(object->f_0 , gen_tbl_004bd918);
  offset = 2;
  entry = ((void *) object) + 0x28;
  do
  {
    offset = offset + (-1);
    entry->f_0 = 0;
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry = ((void *) entry) + 0xc;
  }
  while (offset != (-1));
  gen_callee_35f4d7_003182bc(((void *) object) + 0x4c);
  gen_callee_47967b_003a4600(((void *) object) + 0x28, 0x10);
  gen_callee_47967b_003a4600(((void *) object) + 0x34, 0x10);
  gen_callee_47967b_003a4600(((void *) object) + 0x40, 0x10);
  return;
}
