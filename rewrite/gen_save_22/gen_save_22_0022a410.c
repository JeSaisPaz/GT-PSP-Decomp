/* GT PSP EBOOT 0x0022a410 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022a410(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_8484d0 *object4)
{
  u32 result;
  GenObj_save_22_0022a410_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_22_0022a410_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    result = GT_LOAD_FN(GenVfn_0022a410_1, GT_LOAD_P(GenVt_0022a410_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_7a24dc_003052e4(result);
    if (value3 == 2)
    {
      entry = GT_LOAD_P(GenObj_save_22_0022a410_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
      }
      result = GT_LOAD_FN(GenVfn_0022a410_1, GT_LOAD_P(GenVt_0022a410_ptr, entry->f_0)->f_3c)(entry);
      gen_callee_4e26a2_003052fc(result);
      return;
    }
  }
  return;
}
