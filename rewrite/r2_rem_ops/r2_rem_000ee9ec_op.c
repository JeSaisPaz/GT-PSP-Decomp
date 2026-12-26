/* GT PSP EBOOT 0x000ee9ec - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000ee9ec_op(s32 value, s32 value2)
{
  GenObj_rem_000ee9ec_tmp *entry;
  void *handle;
  if ((value == 1) && (value2 == 0xffff))
  {
    entry = gen_callee_f534dd_003b5194();
    handle = gen_callee_855264_00397f48();
    GT_STORE_P(entry->f_8_ptr1 , handle);
    GT_STORE_P(entry->f_4 , gen_str_0049cb70);
  }
  return;
}
