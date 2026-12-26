/* GT PSP EBOOT 0x000e50f0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e50f0_op(GenObj_rem_arg0_9ebeb3 *object)
{
  GenObj_rem_000e50f0_tmp *entry;
  s32 offset;
  object->f_8 = 9;
  object->f_0 = 0xffffffff;
  object->f_4 = 3;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_11 = 0;
  object->f_12 = 0;
  object->f_13 = 0;
  object->f_14 = 0;
  object->f_15 = 1;
  object->f_16 = 0;
  object->f_17 = 1;
  object->f_18 = 0;
  object->f_19 = 0;
  object->f_1c = 0;
  object->f_20 = 0xffff;
  object->f_22 = 0;
  object->f_24 = 0;
  object->f_28 = 0;
  object->f_2c = 0;
  object->f_1fc = 0xffffffff;
  gen_callee_fb680c_000cc578(((void *) object) + 0x200);
  object->f_2a0 = 0xff;
  object->f_2a1 = 0;
  object->f_2a2 = 0;
  entry = gen_callee_0c0786_0035e344(0x3c);
  gen_callee_79e11c_00324d34(entry);
  entry->f_2c = 0;
  entry->f_30 = 0;
  offset = 0;
  entry->f_34 = 0;
  entry->f_38 = 0;
  object->f_2d0 = 0;
  object->f_2d4 = 0;
  object->f_2b4 = 1;
  GT_STORE_P(object->f_2b0_ptr1 , entry);
  object->f_2bc = 0xffffffff;
  object->f_2c8 = 3;
  object->f_2d8 = 0xffffffff;
  object->f_2dc = 0xffffffff;
  object->f_2b5 = 0;
  object->f_2b6 = 0;
  object->f_2b7 = 0;
  object->f_2b8 = 0xffffffff;
  object->f_2c0 = 0;
  object->f_2c4 = 3;
  object->f_2e0 = 0;
  object->f_2e4 = 0;
  GT_STORE_P(object->f_2e8 , gen_tbl_004bf778);
  object->f_2f4 = 0;
  object->f_2ec = 0;
  object->f_2f0 = 0;
  do
  {
    offset = offset + 1;
    object->f_2a4 = 0;
    object = (void *) (&object->f_4);
  }
  while (offset != 3);
  return;
}
