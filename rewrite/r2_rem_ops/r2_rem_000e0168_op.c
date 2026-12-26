/* GT PSP EBOOT 0x000e0168 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e0168_op(GenObj_rem_arg0_81cd86 *object, void *value2, u32 value3)
{
  GenFrame_000e0168 frame;
  GenObj_rem_000e0168_ptr *entry;
  s32 offset;
  s32 offset2;
  GenObj_rem_000e0168_ptr2 *entry2;
  s32 offset3;
  void *handle;
  void *handle2;
  s32 result;
  entry = GT_LOAD_P(GenObj_rem_000e0168_ptr, object->f_0);
  result = entry->f_ac;
  offset = GT_LOAD_FN(GenVfn_000e0168_2, GT_LOAD_P(GenVt_000e0168_ptr, entry->f_0)->f_44)(entry, &frame.f_240, gt_ptr_from_u32(value3));
  if (offset != 0)
  {
    gen_callee_06aaaf_000eb438(result, 0x34, frame.f_240, 0);
    gen_callee_06aaaf_000eb438(result, 0x35, (s32) frame.f_23c, ((s32) frame.f_23c) >> 0x1f);
    gen_callee_06aaaf_000eb438(result, 0x36, (s32) frame.f_23b, ((s32) frame.f_23b) >> 0x1f);
    gen_callee_06aaaf_000eb438(result, 0x37, (s32) frame.f_23a, ((s32) frame.f_23a) >> 0x1f);
    gen_callee_06aaaf_000eb438(result, 0x38, (s32) frame.f_239, ((s32) frame.f_239) >> 0x1f);
  }
  entry2 = (void *) frame.f_238;
  gen_callee_65709b_00332018(entry2, 0, 0x200);
  offset = GT_LOAD_FN(GenVfn_000e0168_1, GT_LOAD_P(GenVt_000e0168_obj1, ((GenObj_rem_000e0168_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e0168_ptr, object->f_0)))->f_0)->f_48)((void *) GT_LOAD_P(GenObj_rem_000e0168_ptr, object->f_0), entry2, 0xffffffff);
  if (0 < offset)
  {
    handle = ((void *) value2) + 0x100;
    handle2 = ((void *) value2) + 0x200;
    offset3 = 0;
    do
    {
      offset2 = gen_callee_0fe562_00331f60(value2);
      gen_callee_7dc598_00333640(((void *) value2) + offset2, gen_str_0049cab8, entry2->f_0, entry2->f_4);
      offset2 = gen_callee_0fe562_00331f60(handle);
      gen_callee_7dc598_00333640(((void *) handle) + offset2, gen_str_0049cab8, entry2->f_0, entry2->f_8);
      offset2 = gen_callee_0fe562_00331f60(handle2);
      offset3 = offset3 + 1;
      gen_callee_7dc598_00333640(((void *) handle2) + offset2, gen_str_0049cab8, entry2->f_0, entry2->f_c);
      entry2 = ((void *) entry2) + 0x10;
    }
    while (offset != offset3);
    offset = gen_callee_0fe562_00331f60(value2);
    *((u8 *) (((void *) (((void *) value2) + offset)) + (-1))) = 0;
    offset = gen_callee_0fe562_00331f60(handle);
    *((u8 *) (((void *) (((void *) handle) + offset)) + (-1))) = 0;
    offset = gen_callee_0fe562_00331f60(handle2);
    *((u8 *) (((void *) (((void *) handle2) + offset)) + (-1))) = 0;
    gen_callee_cdd41f_000eb430(result, 0x2b, value2);
    gen_callee_cdd41f_000eb430(result, 0x2c, handle);
    gen_callee_cdd41f_000eb430(result, 0x2d, handle2);
  }
  return;
}
