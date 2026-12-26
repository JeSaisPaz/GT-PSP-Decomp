/* GT PSP EBOOT 0x000679ac - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_000679ac(GenObj_front_06_arg0_2111a3 *value, s32 value2, s8 *object3)
{
  s32 offset;
  u32 result;
  if (object3 == 0)
  {
    object3 = (void *) gen_str_0049b6b4;
  }
  offset = gen_callee_76578e_000679a4(value, gen_tbl_0049b6bc, object3);
  if (offset != 0)
  {
    offset = gen_callee_35e578_000669a0(offset, 2);
    if (offset != 0)
    {
      *((s32 *) (((void *) (((void *) GT_LOAD_P(void, value->f_4)) + (value2 * 4))) + 0x48)) = offset;
      result = gen_callee_8aa686_0006e3e8(offset);
      gen_callee_4097ef_00066fc8(value, value2, offset + 0xc, result);
      return 1;
    }
  }
  return 0;
}
