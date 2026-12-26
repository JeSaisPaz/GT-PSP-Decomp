/* GT PSP EBOOT 0x000818b0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000818b0(GenObj_front_08_arg0_d8523b *value)
{
  GenObj_front_08_000818b0_tmp *entry;
  GenObj_front_08_000818b0_ptr *entry2;
  if (value->f_40 == 0)
  {
    value->f_18c = 0;
    return;
  }
  if (value->f_44 == 0)
  {
    entry = GT_LOAD_P(GenObj_front_08_000818b0_tmp, value->f_68);
  }
  else
  {
    gen_callee_151ba6_003a1fa0(value->f_40, value->f_44, gen_code_00080ef0);
    value->f_44_u32 = 0;
    entry = GT_LOAD_P(GenObj_front_08_000818b0_tmp, value->f_68);
  }
  entry = ((void *) (((void *) entry) + (((u32) entry->f_25) * 8))) + 0x10;
  entry2 = (void *) GT_LOAD_P(void, entry->f_8_ptr);
  entry->f_4 = 0;
  entry->f_8 = 0;
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_front_08_000818b0_tmp, entry2->f_4);
    GT_STORE_P(entry2->f_4_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      value->f_40_u32 = 0;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000818b0_1, GT_LOAD_P(GenVt_000818b0_ptr, entry2->f_0)->f_8)(entry2);
    entry = GT_LOAD_P(GenObj_front_08_000818b0_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      value->f_40_u32 = 0;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000818b0_1, GT_LOAD_P(GenVt_000818b0_ptr, entry2->f_0)->f_c)(entry2);
  }
  value->f_40_u32 = 0;
  label_1:
  value->f_18c = 0;

  return;
}
