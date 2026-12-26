/* GT PSP EBOOT 0x001492e0 - leaf helper */
#include "r3_gen_rows.h"

u32 d_c_add_automobile_001492e0(GenObj_r3_rows_arg0_bd4cc2 *value, s32 value2, u32 value3, u32 value4, GenObj_r3_rows_arg4_b293d0 *object5, GenObj_r3_rows_arg4_b293d0 *object6, GenObj_r3_rows_arg6_dc4904 *value7)
{
  GenFrame_001492e0 frame;
  GenObj_r3_rows_001492e0_tmp *entry;
  u32 result;
  void *handle;
  u32 result2;
  u32 word;
  u32 word2;
  GenObj_r3_rows_arg4_b293d0 *entry2;
  u32 *handle2;
  u8 result3;
  if (value2 < value->f_8)
  {
    entry = gen_callee_00148f40(value, value2);
    result = 0;
    if (entry->f_4 != 0)
    {
      entry->f_8 = 0;
      result3 = 0xff;
      if (value7 != 0)
      {
        result3 = value7->f_1;
      }
      result = gen_callee_001492c0(value3);
      handle = gen_callee_00148ff8(value, value2);
      gen_callee_001515b4(handle, value, value2);
      handle2 = ((void *) object5) + 0x690;
      entry2 = (void *) frame.f_6c0;
      do
      {
        result2 = object5->f_4;
        word = object5->f_8;
        word2 = object5->f_c;
        entry2->f_0 = object5->f_0;
        object5 = ((void *) object5) + 0x10;
        entry2->f_4 = result2;
        entry2->f_8 = word;
        entry2->f_c = word2;
        entry2 = ((void *) entry2) + 0x10;
      }
      while (((void *) object5) != handle2);
      result2 = gen_callee_00149048(value);
      gen_callee_00153478(frame.f_6c0, result3, result2, gen_str_0049e2b4);
      gen_callee_00147efc(&frame.f_6d0);
      if (object6 != 0)
      {
        frame.f_6d0 = object6->f_0;
        frame.f_6cc = object6->f_4;
        frame.f_6c4 = object6->f_c;
        frame.f_6c8 = object6->f_8;
      }
      gen_callee_0013c8d0(handle, frame.f_6c0, result, value4, value2, &frame.f_6d0, gt_ptr_from_u32(0), result3);
      result = 1;
    }
  }
  else
  {
    result = 0;
  }
  return result;
}
