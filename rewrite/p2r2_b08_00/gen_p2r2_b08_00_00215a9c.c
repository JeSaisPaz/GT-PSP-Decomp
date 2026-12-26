/* GT PSP EBOOT 0x00215a9c - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00215a9c(Arg0Object_023de6 *value, void *object2, u32 value3)
{
  u32 result;
  result = 0;
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (-0xc)))) != 0)
  {
    result = gen_p2r2_b08_00_00215728(gt_u32_from_ptr(value), object2, value3, GT_LOAD_P(void, value->voidptr_4), value->u8_34 == 0 ? gen_str_0048a34c : 0);
  }
  return result;
}
