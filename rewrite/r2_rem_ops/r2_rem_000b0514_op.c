/* GT PSP EBOOT 0x000b0514 - leaf helper */
#include "r2_rem_ops.h"

void *r2_rem_000b0514_op(s32 value, u32 value2)
{
  GenFrame_000b0514 frame = {0};
  u32 result;
  u32 result2;
  u32 result3;
  frame.f_20[0] = value2;
  result = gen_callee_003ad814(frame.f_20, value + 0x3c);
  result2 = gen_callee_003ad840(result, value + 0xf0);
  result3 = gen_callee_003ad86c(result2, value + 0x1b8);
  return gt_ptr_from_u32(gen_callee_003ace20(result3, value + 0x3fc));
}
