/* GT PSP EBOOT 0x0008ce8c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008ce8c(void *value, GenObj_front_08_arg1_d960dc *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenObj_front_08_0008ce8c_tmp *entry;
  u32 result;
  GenObj_front_08_0008ce8c_tmp3 *entry2;
  u32 word;
  u32 *cursor;
  u16 *handle;
  s32 offset;
  s32 state;
  u64 result2;
  gen_callee_eef03f_0008ccc8(value);
  entry = gen_callee_105d27_0008b548(value);
  entry->f_64 = ((u32) value3) << 0x18;
  handle = (void *) (((void *) entry) + 0x70);
  cursor = (void *) (((void *) entry) + 0x88);
  result = value2->f_38;
  entry->f_e0 = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
  result2 = gen_callee_c7de8e_00329ee4();
  word = (u32) (((u64) result2) >> 0x20);
  result = (u32) result2;
  entry->f_18 = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  entry->f_1c = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
  offset = 0;
  do
  {
    entry2 = gen_callee_52846c_000db13c(value2, offset);
    result = entry2->f_70;
    cursor[-4] = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
    state = offset + 1;
    result = entry2->f_7c;
    *cursor = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
    result = gen_callee_c80bf9_000d61c8(value2, offset);
    *handle = ((u16) ((result & 0xff) << 8)) | (((u16) (result >> 8)) & 0xff);
    cursor = ((void *) cursor) + 4;
    handle = ((void *) handle) + 2;
    offset = state;
  }
  while (state != 4);
  if ((value3 == 0) || (value2->f_628 == 0))
  {
    entry->f_6c = 0;
  }
  else
  {
    result = gen_callee_cd8ffc_000caf68(gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x628))));
    entry->f_6c = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
  }
  return;
}
