/* GT PSP EBOOT 0x00287b9c - argbilt double update wrapper */
#include "r5_up116.h"

u32 r5_up116_00287b9c(R5Up116_DoubleValue *value, void *holder)
{
  R5Up116_HRef slot = {0};
  s64 result;
  result = up116_callee_0036d2b0(value->low, value->high, 0, 0x3ff00000);
  value->low = (u32) result;
  value->high = (u32) (((u64) result) >> 32);
  up116_callee_00287098(&slot, 0, value->low, value->high);
  if (holder != (void *) &slot)
  {
    up116_callee_00257ad8(holder, GT_LOAD_P(void, slot.object));
  }
  return up116_callee_002579ec(&slot);
}
