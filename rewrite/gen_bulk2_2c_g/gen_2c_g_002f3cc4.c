/* GT PSP EBOOT 0x002f3cc4 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f3cc4(s32 value)
{
  value = gen_data_005431bc + value;
  if (GT_LOAD_P(void, gen_ptr_005431c0) != 0)
  {
    gen_callee_0034e578((*((s32 *) (GT_LOAD_P(void, gen_ptr_005431c0) + 0x18))) + (value * 0x98));
    return;
  }
  if ((value < 4) && (((u32 *) (void *) gen_arru8_005431c4)[value * 4] != 0))
  {
    gen_callee_003531d0(0xffffffff, 0);
    gen_callee_00351af8(0, ((u32 *) (void *) gen_arru8_005431c4)[value * 4], ((u32 *) (void *) gen_arru8_005431d0)[value * 4], ((u32 *) (void *) gen_arru8_005431c8)[value * 4]);
    gen_callee_00351924(0, ((u32 *) (void *) gen_arru8_005431c8)[value * 4], ((u32 *) (void *) gen_arru8_005431cc)[value * 4]);
    gen_callee_00351820(1.0f, 1.0f);
    gen_callee_003517e0(0.0f, 0.0f);
    gen_callee_00351aac(3, 1);
    gen_callee_00351aac(4, 1);
    gen_callee_00351aac(2, 0x8000);
    gen_callee_00351aac(0, 0);
    gen_callee_00351aac(8, 0);
    gen_callee_00351aac(9, 0);
    return;
  }
  return;
}
