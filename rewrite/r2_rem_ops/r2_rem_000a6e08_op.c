/* GT PSP EBOOT 0x000a6e08 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000a6e08_op(s32 *object, u32 value2, void *value3)
{
  GenFrame_000a6e08 frame;
  GenObj_rem_000a6e08_obj1 *entry;
  u32 result;
  s32 offset;
  s32 prev;
  result = gen_callee_673118_000a2088(value3);
  gen_callee_0e6c55_0009cdd4(10, 0, result, frame.f_38, 0x20);
  frame.f_40 = 0;
  GT_STORE_P(frame.f_3c , 0);
  gen_callee_1bcd25_003a89ec((*object) + 0x4c, *object, frame.f_38, gen_str_0049c97c, value2, gen_code_003a8228, 0x10, &frame.f_40);
  entry = GT_LOAD_P(GenObj_rem_000a6e08_obj1, frame.f_3c);
  if (entry != 0)
  {
    prev = entry->f_4;
    entry->f_4 = prev - 1;
    if (prev == 1)
    {
      GT_LOAD_FN(GenVfn_000a6e08_1, GT_LOAD_P(GenVt_000a6e08_obj1, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset - 1;
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000a6e08_1, GT_LOAD_P(GenVt_000a6e08_obj1, entry->f_0)->f_c)(entry);
      }
    }
  }
  return;
}
