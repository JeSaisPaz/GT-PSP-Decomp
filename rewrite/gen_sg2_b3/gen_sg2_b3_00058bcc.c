/* GT PSP EBOOT 0x00058bcc - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

s32 gen_sg2_b3_00058bcc(GenObj_sg2_b3_arg0_fd4d6c *object, u32 value2, u32 value3, u32 value4_word, u32 value5, void *value6)
{
  u8 value4 = (u8) value4_word;
  GenObj_sg2_b3_00058bcc_tmp *entry;
  s32 offset;
  u64 result;
  gen_callee_a875ed_003304e0(((void *) object) + 8);
  offset = ((s32 *) GT_LOAD_P(GenObj_sg2_b3_00058bcc_tmp, object->f_0))[1];
  if (offset < 4)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_00058bcc_tmp, object->f_0)->f_0_ptr1) + (offset * 0x188);
    gen_callee_1dbefd_00059480(entry, value2);
    gen_callee_f9e90c_00059ab0(entry, value3);
    gen_callee_f5e771_00059bf4(entry, value4, value5, value6);
    result = gen_callee_19a1bf_00057bd8(object);
    entry->f_38 = (s32) result;
    entry->f_3c = ((u32) (((u64) result) >> 0x20)) | (offset << 0x18);
    GT_LOAD_P(GenObj_sg2_b3_00058bcc_tmp, object->f_0)->f_4 = offset + 1;
  }
  else
  {
    offset = -1;
  }
  gen_callee_bdf83c_0033057c(((void *) object) + 8);
  return offset;
}
