/* GT PSP EBOOT 0x0046b004 - leaf helper */
#include "g2m_b17.h"
Arg0Object_e7745f *gen_g2m_b17_0046b004(Arg0Object_e7745f *object, u32 value2, s32 value3, s32 value4)
{
  Frame_0046b004 frame;
  u8 word;
  u32 offset;
  u8 *aux_ptr;
  void *temp_ptr;
  s32 delta;
  u8 *cursor;
  u32 distance;
  u8 *data_ptr;
  void *work_ptr;
  s32 state;
  void *scan_ptr;
  FUN_00470968(frame.slot_4c, value3, value4, frame.slot_4e);
  word = gen_u8_004d7e28;
  delta = *((s32 *) (GT_LOAD_P(u8, frame.slot_4c[0]) + (-0xc)));
  GT_STORE_P(object->ptr_0 , (void *) ((void *) gen_arru8_005734a4));
  work_ptr = GT_LOAD_P(u8, frame.slot_4c[0]) + delta;
  distance = (value4 - value3) * 2;
  temp_ptr = (void *) GT_LOAD_P(u8, frame.slot_4c[0]);
  while (1)
  {
    data_ptr = __builtin_alloca((distance + 0x1e) & 0xfffffff0);
    offset = FUN_0035c890(value2, data_ptr, temp_ptr, distance);
    if (distance <= offset)
    {
      data_ptr = __builtin_alloca((offset + 0x1f) & 0xfffffff0);
      distance = offset + 1;
      offset = FUN_0035c890(value2, data_ptr, temp_ptr, distance);
    }
    fn_str_basic_string_append_00471af8(object, data_ptr, offset);
    scan_ptr = (void *) FUN_374c_00331f60(temp_ptr);
    if (work_ptr == (((u32) ((__UINTPTR_TYPE__) temp_ptr)) + scan_ptr))
      break;
    cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
    offset = (*((s32 *) (cursor + (-0xc)))) + 1;
    temp_ptr = ((u8 *) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) + scan_ptr)) + 1;
    if (((*((u32 *) (cursor + (-8)))) < offset) || (0 < (*((s32 *) (cursor + (-4))))))
    {
      FUN_00471840(object, offset);
      cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
    }
    else
    {
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
    }
    *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) scan_ptr))) = 0;
    scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    *((u32 *) (scan_ptr + (-4))) = 0;
    *((u32 *) (scan_ptr + (-0xc))) = offset;
    *((u8 *) (scan_ptr + offset)) = word;
  }

  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_4c[0]), gen_arru8_00573498))
  {
    thunk_FUN_fc43_00360654(GT_LOAD_P(u8, frame.slot_4c[0]) + (-0xc), frame.slot_50);
  }
  return object;
}
