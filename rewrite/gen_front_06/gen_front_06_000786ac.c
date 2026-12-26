/* GT PSP EBOOT 0x000786ac - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000786ac(GenObj_front_06_arg0_784831 *object, u32 value2)
{
  GenObj_front_06_000786ac_ptr *entry;
  u32 *handle;
  s32 offset;
  offset = 0x18;
  GT_STORE_P(object->f_0 , gen_tbl_004bbe88);
  entry = gen_callee_0c0786_0035e344(0x368);
  entry->f_0 = value2;
  handle = ((void *) entry) + 4;
  do
  {
    offset = offset + (-1);
    gen_callee_b4e2b0_002be6a4(((void *) handle) + 8, 0);
    handle = ((void *) handle) + 12;
  }
  while (offset != 0);
  handle = ((void *) entry) + 0x124;
  offset = 0x30;
  do
  {
    offset = offset + (-1);
    gen_callee_b4e2b0_002be6a4(((void *) handle) + 8, 0);
    handle = ((void *) handle) + 12;
  }
  while (offset != 0);
  entry->f_364 = 0;
  entry->f_366 = 0;
  GT_STORE_P(object->f_4_ptr1 , entry);
  if ((gen_u8_005713f8 == '\0') && ((offset = gen_callee_0e5a05_0036041c(gen_arrs8_005713f8), offset != 0)))
  {
    GT_STORE_P(gen_ptr_00571400 , gen_tbl_004bbed8);
    gen_callee_a3228d_00360494(gen_arru8_005713f8);
  }
  GT_STORE_P(object->f_8 , gen_arru8_00571400);
  return;
}
