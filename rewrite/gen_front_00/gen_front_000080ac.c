/* GT PSP EBOOT 0x000080ac - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_000080ac(u8 *value, s32 *object2)
{
  GenFrame_000080ac frame;
  gen_callee_003304e0(gt_u32_from_ptr(value));
  if ((*object2) == 0)
  {
    frame.f_20 = 0;
    frame.f_1c = 0;
    gen_callee_0006524c(value + 0x30, &frame.f_20);
  }
  else
  {
    GT_STORE_P(frame.f_18 , gen_code_00008838);
    GT_STORE_P(frame.f_14 , value);
    gen_callee_0006524c(value + 0x30, &frame.f_18);
  }
  if (object2 != ((void *) (value + 0x208)))
  {
    gen_callee_00257ad8((void *) (value + 0x208), *object2);
  }
  gen_callee2_0033057c(value);
  return;
}
