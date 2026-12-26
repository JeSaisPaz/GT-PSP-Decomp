/* GT PSP EBOOT 0x0007c874 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007c874(GenObj_front_06_arg0_b8749d *value)
{
  u32 word;
  s32 offset;
  GenObj_front_06_0007c874_ptr *entry;
  entry = (void *) GT_LOAD_P(void, value->f_34_ptr);
  value->f_30 = 0;
  value->f_34 = 0;
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      word = value->f_38;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0007c874_1, GT_LOAD_P(GenVt_0007c874_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      word = value->f_38;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0007c874_1, GT_LOAD_P(GenVt_0007c874_ptr, entry->f_0)->f_c)(entry);
  }
  word = value->f_38;
  label_1:
  value->f_38 = word & 0xfffffffe;

  return;
}
