/* GT PSP EBOOT 0x00342904 - attach a newly allocated node to an object */
#include "gen_bulk2_33_a_nt.h"

void *gen_33_a_nt_00342904(GenObj_33_a_nt_arg0_099d68 *object, u32 identifier)
{
  u32 *allocation;
  GT_LOAD_FN(GenVfn_00342904_1, GT_LOAD_P(GenVt_00342904_object, object->f_0)->f_14)(object, gt_ptr_from_u32(identifier));
  allocation = gen_callee_00328b18(object->f_28, 0xc, 0x10);
  if (allocation != 0)
  {
    gen_callee_0044e354(allocation, identifier);
  }
  gen_callee_0031bbec((u8 *)object + 0x2c, allocation);
  return GT_LOAD_FN(GenVfn_00342904_2, GT_LOAD_P(GenVt_00342904_object, object->f_0)->f_18)(object);
}
