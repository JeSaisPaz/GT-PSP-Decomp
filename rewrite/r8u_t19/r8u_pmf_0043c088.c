/* GT PSP EBOOT 0x0043c088 - member-function dispatch loop through a PMF descriptor. */
#include "r8u_t19.h"
#pragma GCC diagnostic ignored "-Wcast-align"

GenPmfObject *r8u_pmf_0043c088(GenPmfObject *self, const GenPmfTarget *target, u32 arg, u32 value4)
{
  const u8 *desc = (const u8 *)gt_ptr_from_u32(value4);
  u32 base = *(const u32 *)desc;
  s32 adjust = *(const s32 *)(desc + 4);
  u8 flag = desc[8];
  u8 *cursor = (u8 *)target;
  u8 *end = (u8 *)gt_ptr_from_u32(arg);
  u8 *out = (u8 *)self;
  while (cursor != end)
  {
    u8 *object = cursor + (adjust >> 1);
    GenPmfDispatchFn fn;
    if ((adjust & 1) != 0)
    {
      const u8 *vtable = GT_LOAD_P(const u8, ((GenPmfObject *)object)->vtable);
      fn = GT_LOAD_FN(GenPmfDispatchFn, *(const u32 *)(vtable + base));
    }
    else
    {
      fn = GT_LOAD_FN(GenPmfDispatchFn, base);
    }
    fn((GenPmfObject *)object, flag);
    cursor += 0x20;
  }
  *(u32 *)out = base;
  *(u32 *)(out + 4) = (u32)adjust;
  out[8] = flag;
  return self;
}
