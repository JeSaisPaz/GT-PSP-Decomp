/* GT PSP EBOOT 0x00085ae8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00085ae8(GenVtObj_front_08_004bd9ec *object, u32 value2)
{
  GenVtObj_front_08_004bd9ec *entry;
  s32 offset;
  gen_callee_a3cabb_000859d4(object, value2);
  GT_STORE_P(object->f_0_ptr1 , gen_tbl_004bd9b0);
  GT_STORE_P(object->f_8_ptr1 , gen_tbl_004bd9ec);
  offset = 2;
  entry = ((void *) object) + 0x1c;
  do
  {
    offset = offset + (-1);
    entry->f_0 = 0;
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry = ((void *) entry) + 0xc;
  }
  while (offset != (-1));
  gen_callee_35f4d7_003182bc(((void *) object) + 0x40);
  gen_callee_10063a_003a5cc4(((void *) object) + 0x1c, 0x10);
  gen_callee_10063a_003a5cc4(((void *) object) + 0x28, 0x10);
  gen_callee_10063a_003a5cc4(((void *) object) + 0x34, 0x10);
  return;
}
