/* GT PSP EBOOT 0x003821c0 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_003821c0(GenObj_33_k_arg0_d282e1 *value, u32 value2)
{
  GenFrame_003821c0 frame;
  void *handle;
  u32 offset;
  gen_callee_00272aa0(frame.f_20);
  handle = GT_LOAD_P(void, value->f_18);
  offset = ((s32) (((void *) handle) - ((void *) GT_LOAD_P(void, value->f_14)))) >> 2;
  if (value2 < offset)
  {
    gen_callee_00381798(&value->f_14, ((void *) GT_LOAD_P(void, value->f_14)) + (value2 * 4), handle);
  }
  else
  {
    gen_callee_00381f30(&value->f_14, handle, value2 - offset, frame.f_20);
  }
  return gen_callee_002579ec(frame.f_20);
}
