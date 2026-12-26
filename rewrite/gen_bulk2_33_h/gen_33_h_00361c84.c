/* GT PSP EBOOT 0x00361c84 - leaf helper */
#include "gen_bulk2_33_h.h"

u32 gen_33_h_00361c84(void)
{
  GenObj_33_h_00361c84_ptr *entry;
  u32 word;
  entry = gen_callee_0035e100();
  word = 0;
  if (((void *) GT_LOAD_P(GenObj_33_h_GenObjNest_00361c84_1, entry->f_0)) != 0)
  {
    word = GT_LOAD_P(GenObj_33_h_GenObjNest_00361c84_1, entry->f_0)->f_0;
  }
  return word;
}
