/* GT PSP EBOOT 0x000ef084 - adapted operation */
#include "r2_leaf_ptr.h"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r2_leafp_000ef084_get_int_0x4(GenObj_mech_lp_arg0_5d017e *arg, GenObj_mech_lp_arg1_71354f *arg_b)
{
  u32 slot;
  GenObj_mech_lp_000ef084_tmp2 *item;
  s32 status;
  float fvalue;
  float fvalue2;
  item = (GenObj_mech_lp_000ef084_tmp2 *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_4_ptr)) + (arg_b->f_c * 0x40));
  fvalue2 = GenDivF(arg->f_1bc, GenNegF(arg_b->f_8));
  fvalue = GenMulF(GenMulF(item->f_c, item->f_10), *((float *)(void *)(((u8 *) arg) + (((u32) item->f_3) * 0x38) + 0x4c)));
  if (arg->f_38 == '\0')
  {
    fvalue = GenMulF(fvalue, 255.0f);
  }
  else
  {
    if (!((fvalue2) < (1.0f)))
    {
      fvalue2 = 1.0f;
    }
    fvalue = GenMulF(fvalue, GenAddF(GenMulF(fvalue2, arg->f_1b8), arg->f_1b4));
  }
  status = gt_fpu_trunc_w(GenMulF(fvalue, arg->f_19c));
  slot = 0xff000000;
  if (status < 0x100)
  {
    slot = status << 0x18;
  }
  return item->f_4 | slot;
}
