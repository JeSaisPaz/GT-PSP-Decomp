/* GT PSP EBOOT 0x004517cc - leaf helper */
#include "r8u_t24.h"

GenObj_t24_arg0_5f4a0e *r8u_t24_004517cc(GenObj_t24_arg0_5f4a0e *object, GT_PTR32(u32) *slot)
{
  GenFrame_004517cc frame;
  u32 *cursor;
  u8 *record;
  GenObj_t24_004517cc_ptr *entry;
  s32 offset;
  cursor = GT_LOAD_P(u32, *slot);
  record = (u8 *) slot;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  offset = (s32) cursor[-3];
  object->f_4 = 0xffffffff;
  object->f_0 = 0xffffffff;
  if ((*((u32 *) (void *) (record + offset + 0x14)) & 5) == 0)
  {
    entry = GT_LOAD_P(GenObj_t24_004517cc_ptr, *((GT_PTR32(GenObj_t24_004517cc_ptr) *) (void *) (record + offset + 0x78)));
    GT_LOAD_FN(GenVfn_004517cc_1, GT_LOAD_P(GenVt_004517cc_ptr, entry->f_0)->f_10)(&frame.f_30, entry, 0, 0, 1, 8);
    object->f_0 = frame.f_30;
    object->f_4 = frame.f_2c;
    object->f_8 = frame.f_28;
    object->f_c = frame.f_24;
    object->f_10 = frame.f_20;
    object->f_14 = frame.f_1c;
    object->f_18 = frame.f_18;
    object->f_1c = frame.f_14;
    return object;
  }
  return object;
}
