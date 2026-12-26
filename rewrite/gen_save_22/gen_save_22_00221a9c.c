/* GT PSP EBOOT 0x00221a9c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00221a9c(u8 *object, s32 value2, GenObj_save_22_arg2_1d119c *object3)
{
  GenFrame_00221a9c frame;
  GenObj_save_22_00221a9c_ptr *entry;
  float fvalue;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00221a9c_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6fbc);
    }
    fvalue = (float) GT_LOAD_FN(GenVfn_00221a9c_1, GT_LOAD_P(GenVt_00221a9c_ptr, entry->f_0)->f_54)(entry);
    if (gen_data_0056550c != 0)
    {
      fvalue = (float) gen_callee_672e5d_00344eac(GenMulF(fvalue, 0.2777778f), gen_arrs32_0056550c);
    }
    gen_callee_be5e01_00281b1c(frame.f_20, (s32) GenAddF(fvalue, 0.5f));
    if (((void *) object) != frame.f_20)
    {
      gen_callee_421647_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
