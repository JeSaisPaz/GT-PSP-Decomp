/* GT PSP EBOOT 0x0021c360 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021c360(void *value, s32 value2, GenObj_save_21_arg2_25fea0 *object3)
{
  void *handle;
  GenObj_save_21_0021c360_ptr *entry;
  u32 result;
  if (0 < value2)
  {
    handle = gen_callee_39cc9e_002bf2a4();
    entry = GT_LOAD_P(GenObj_save_21_0021c360_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a66b4);
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0021c360_1, GT_LOAD_P(GenVt_0021c360_ptr, entry->f_0)->f_54)(entry));
    gen_callee_7fdd62_002bf384(gt_fpu_from_bits(result), handle);
  }
  return gen_callee_6454cc_0021c2f0(value, value2, object3, 5);
}
