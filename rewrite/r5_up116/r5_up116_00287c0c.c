/* GT PSP EBOOT 0x00287c0c - argbilt double update wrapper */
#include "r5_up116.h"

u32 r5_up116_00287c0c(R5Up116_DoubleValue *value, void *holder)
{
  R5Up116_HRef slot = {0};
  s64 result;
  u32 low = value->low;
  u32 high = value->high;
  result = up116_callee_0036d328(low, high, 0, 0x3ff00000);
  value->low = (u32) result;
  value->high = (u32) (((u64) result) >> 32);
  up116_callee_00287098(&slot, 0, low, high);
  if (holder != (void *) &slot)
  {
    up116_callee_00257ad8(holder, GT_LOAD_P(void, slot.object));
  }
  return up116_callee_002579ec(&slot);
}
