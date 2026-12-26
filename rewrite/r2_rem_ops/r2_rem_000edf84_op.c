/* GT PSP EBOOT 0x000edf84 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000edf84_op(GenObj_rem_arg0_be20b4 *object)
{
  GenObj_rem_000edf84_ptr *entry;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004bfb30);
  gen_callee_43eac0_00324dcc(((void *) object) + 4);
  object->f_2c = 0;
  entry = ((void *) object) + 0x30;
  offset = 2;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry->f_0 , gen_tbl_004bfba8);
    entry->f_404 = 0;
    entry = ((void *) entry) + 0x408;
  }
  while (offset != 0);
  object->f_840 = 0x12345678;
  gen_callee_7e3551_000f1afc(((void *) object) + 0x844);
  object->f_9c8 = 0xffffffff;
  object->f_9cc = 0;
  object->f_9b8 = 0;
  object->f_9bc = 0;
  object->f_9c4 = 0;
  return;
}
