/* GT PSP EBOOT 0x000eaf20 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eaf20_op(GenObj_rem_arg0_215e60 *object)
{
  GenObj_rem_000eaf20_ptr *entry;
  u32 *handle;
  s32 offset;
  offset = 4;
  entry = gen_callee_0c0786_0035e344(0x3c);
  gen_callee_82a81b_003043e4(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004bfa20);
  GT_STORE_P(entry->f_38_ptr1 , object);
  GT_STORE_P(object->f_0_ptr1 , entry);
  handle = gen_callee_7e7948_0036061c(0x240);
  entry = (void *) handle;
  do
  {
    GT_STORE_P(entry->f_0_ptr1 , 0);
    entry->f_88 = 0;
    offset = offset + (-1);
    gen_callee_65709b_00332018(((void *) entry) + 0x48, 0, 0x40);
    entry = ((void *) entry) + 0x90;
  }
  while (offset != 0);
  GT_STORE_P(object->f_4 , handle);
  gen_callee_43eac0_00324dcc(((void *) object) + 8);
  return;
}
