/* GT PSP EBOOT 0x000d70ac - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d70ac_op(GenObj_rem_arg0_04f887 *value, s32 value2)
{
  GenFrame_000d70ac frame;
  GenObj_rem_000d70ac_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000d70ac_ptr, value->f_134);
  if (entry != 0)
  {
    frame.f_20[0] = (u16) value2;
    if ((*((s8 *) (((void *) (((void *) value) + value2)) + 0x78))) != (-1))
    {
      GT_LOAD_FN(GenVfn_000d70ac_1, GT_LOAD_P(GenVt_000d70ac_ptr, entry->f_0)->f_44)(entry, ((void *) value) + 4, frame.f_20, 1, *((u32 *) (((void *) value) + 0x134)), value2);
      *((u8 *) (((void *) (((void *) value) + value2)) + 0x78)) = 0xff;
    }
  }
  return;
}
