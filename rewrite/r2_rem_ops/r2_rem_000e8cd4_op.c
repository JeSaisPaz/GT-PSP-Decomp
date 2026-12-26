/* GT PSP EBOOT 0x000e8cd4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r2_rem_000e8cd4_op(GenObj_rem_arg0_905242 *object, u32 value2_word, u8 *value3, u32 value4, u32 value5, u32 value6)
{
  u8 value2 = (u8) value2_word;
  GenFrame_000e8cd4 frame;
  GenObj_rem_000e8cd4_ptr *entry;
  u8 *handle;
  s32 offset;
  s32 state;
  frame.f_30 = GT_LOAD_FN(GenVfn_000e8cd4_2, GT_LOAD_P(GenVt_000e8cd4_object, object->f_0)->f_18)(object, 0, value3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6));
  frame.f_26 = (u16) (value3 != 0);
  if (value3 != 0)
  {
    offset = 0;
    do
    {
      state = offset + 2;
      *(((u16 *)(void *)(((u8 *)(frame.f_24)) + (offset)))) = *((u16 *) (void *) (value3 + offset));
      offset = state;
    }
    while (state != 8);
  }
  handle = frame.f_1c;
  entry = (void *) object;
  do
  {
    *handle = (s8) entry->f_4ac;
    handle = ((void *) handle) + 1;
    entry = ((GenObj_rem_000e8cd4_ptr *)(void *)(((u8 *)(entry)) + (1)));
  }
  while (handle != frame.f_18);
  frame.f_28 = value2 & 0xff;
  return GT_LOAD_FN(GenVfn_000e8cd4_1, GT_LOAD_P(GenVt_000e8cd4_obj1, ((GenObj_rem_000e8cd4_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_f4)((void *) GT_LOAD_P(void, object->f_538), 0, 0xffffffff, 3, &frame.f_30, 0x18);
}
