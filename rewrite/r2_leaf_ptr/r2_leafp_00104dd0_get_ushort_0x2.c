/* GT PSP EBOOT 0x00104dd0 - adapted operation */
#include "r2_leaf_ptr.h"

float r2_leafp_00104dd0_get_ushort_0x2(GenObj_mech_lp_arg0_db137f *arg, GenObj_mech_lp_arg1_c76783 *ctx_b)
{
  GenObj_mech_lp_arg1_c76783 *item;
  u32 index;
  float fvalue;
  float fvalue2;
  fvalue2 = 3.4028235e+38f;
  item = ((void *)( GT_LOAD_P(void, arg->f_c_ptr)));
  if (arg->f_2 != 0)
  {
    index = 0;
    fvalue = item->f_0;
    while (1)
    {
      index = index + 1;
      fvalue = GenAddF(GenAddF(GenMulF(GenSubF(ctx_b->f_0, fvalue), GenSubF(ctx_b->f_0, fvalue)), GenMulF(GenSubF(ctx_b->f_4, item->f_4), GenSubF(ctx_b->f_4, item->f_4))), GenMulF(GenSubF(ctx_b->f_8, item->f_8), GenSubF(ctx_b->f_8, item->f_8)));
      item = (((void *)( item))) + 0xc;
      if (fvalue < fvalue2)
      {
        fvalue2 = fvalue;
      }
      if (index == arg->f_2)
        break;
      fvalue = item->f_0;
    }

  }
  return fvalue2;
}
