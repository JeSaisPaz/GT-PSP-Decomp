/* GT PSP EBOOT 0x000cf020 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000cf020_op(GenObj_rem_arg0_640f23 *object, u32 value2, s32 value3)
{
  GenObj_rem_000cf020_tmp *entry;
  entry = GT_LOAD_P(GenObj_rem_000cf020_tmp, object->f_0);
  if ((*((s32 *) (((void *) gen_arrs32_004d9254) + (value3 * 0x18)))) == 1)
  {
    (*(u8 *) (void *) &GT_LOAD_P(GenObj_rem_GenObjNest_000cf020_1, entry->f_618)->f_0) = 1;
  }
  if (((*((s32 *) (((void *) gen_arrs32_004d924c) + (value3 * 0x18)))) == 2) && ((entry = gen_callee_7960cb_000d22fc(((void *) entry) + 4), entry != 0)))
  {
    entry = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_rem_000cf020_tmp, object->f_0), value2);
    entry->f_4c = 0xb4;
  }
  return;
}
