/* GT PSP EBOOT 0x000e1c88 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e1c88_op(GenObj_rem_arg0_533b63 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenObj_rem_000e1c88_tmp *entry;
  s32 offset;
  s32 offset2;
  s32 state;
  offset2 = 0;
  offset = 0x210;
  entry = GT_LOAD_P(GenObj_rem_000e1c88_tmp, object->f_0);
  entry->f_130 = 0;
  entry->f_134 = 0;
  entry->f_12a = 0;
  entry->f_12c = 0;
  entry->f_128 = 0xffff;
  entry = GT_LOAD_P(GenObj_rem_000e1c88_tmp, object->f_0);
  entry->f_178 = 0xffff;
  entry->f_180 = 0;
  entry->f_184 = 0;
  entry->f_17a = 0;
  entry->f_17c = 0;
  do
  {
    entry = ((void *) GT_LOAD_P(GenObj_rem_000e1c88_tmp, object->f_0)) + offset;
    offset2 = offset2 + 1;
    gen_callee_65709b_00332018(&entry->f_8, 0, 0x80);
    offset = offset + 0x90;
    entry->f_8 = 0xffff;
    entry->f_8c = 0;
    entry->f_90 = 0;
    entry->f_91 = 0;
    entry->f_88 = 0;
  }
  while (offset2 != 4);
  state = gen_callee_dc9bc4_000e111c(object);
  if ((state == 0) && (value2 != '\0'))
  {
    GT_LOAD_FN(GenVfn_000e1c88_1, GT_LOAD_P(GenVt_000e1c88_obj1, ((GenObj_rem_000e1c88_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e1c88_tmp, object->f_0)))->f_0)->f_14)(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
    return;
  }
  return;
}
