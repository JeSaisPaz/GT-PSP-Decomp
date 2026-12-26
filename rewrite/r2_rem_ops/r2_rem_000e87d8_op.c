/* GT PSP EBOOT 0x000e87d8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

GenObj_rem_000e87d8_tmp3 *r2_rem_000e87d8_op(GenObj_rem_arg0_90c899 *value, GenObj_rem_arg1_cd933b *object2, GT_PTR32(void) *object3, GT_PTR32(void) *object4)
{
  GenFrame_000e87d8 frame;
  u32 result;
  u32 result2;
  GenObj_rem_000e87d8_tmp3 *entry;
  GenObj_rem_000e87d8_ptr *entry2;
  void *handle;
  s32 offset;
  GenObj_rem_000e87d8_ptr2 *entry3;
  u32 result3;
  u8 *dyn_buf;
  void *res_ptr;
  GT_LOAD_FN(GenVfn_000e87d8_1, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_d4)(((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538)));
  result3 = 0xffffffff;
  if (object2->f_0 != 0)
  {
    if (object2->f_4 == 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538);
      goto label_1;
    }
    offset = object2->f_4;
    handle = (void *) GT_LOAD_P(void, object2->f_0_ptr);
    dyn_buf = __builtin_alloca((gen_data_004e5c54 + 0x1eU) & 0xfffffff0U);
    entry3 = (GenObj_rem_000e87d8_ptr2 *) (void *) (dyn_buf + offset);
    dyn_buf[0] = 0;
    dyn_buf[1] = 0;
    dyn_buf[2] = 0;
    dyn_buf[3] = 0;
    entry3->f_0 = 3;
    entry3->f_5 = 0;
    entry3->f_4 = 0;
    gen_callee_95a13e_00375a88(dyn_buf, handle, offset);
    result3 = GT_LOAD_FN(GenVfn_000e87d8_2, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_68)(GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538), (s32) ((s16) gen_s16_004d93ac), gen_str_0049cb44, 0, dyn_buf, 0);
    res_ptr = GT_LOAD_FN(GenVfn_000e87d8_3, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_74)(GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538), result3);
    GT_STORE_P(*object3, res_ptr);
  }
  entry2 = (void *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538);
  label_1:
  result = GT_LOAD_FN(GenVfn_000e87d8_5, GT_LOAD_P(GenVt_000e87d8_ptr, entry2->f_0)->f_68)(entry2, (s32) value->f_58c, gen_str_0049cb34, 0, 0, 0);

  res_ptr = GT_LOAD_FN(GenVfn_000e87d8_3, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_74)(GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538), result);
  GT_STORE_P(*object4, res_ptr);
  gen_callee_e5cf48_00332018(&frame.f_70, 0, 0x40);
  frame.f_70 = (((u32) frame.f_70) & 4294967040u) | ((((u32) 0xff) & 255) << 0);
  frame.f_70 = (((u32) frame.f_70) & 4278255615u) | ((((u32) GT_LOAD_FN(GenVfn_000e87d8_4, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_90)(GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))) & 255) << 16);
  frame.f_60 = object2->f_4;
  frame.f_58 = 0;
  frame.f_54 = 0;
  frame.f_38 = 9;
  frame.f_33 = 0xff;
  frame.f_31 = 1;
  frame.f_70 = (((u32) frame.f_70) & 16777215) | ((((u32) 0) & 255) << 24);
  frame.f_5c = 0;
  frame.f_3b = 1;
  frame.f_3c = 0;
  frame.f_40 = 0;
  frame.f_34 = 0xff;
  frame.f_32 = 0;
  if (object2->f_9 != '\0')
  {
    frame.f_40 = object2->f_1c;
  }
  frame.f_68 = result;
  frame.f_64 = result3;
  result3 = GT_LOAD_FN(GenVfn_000e87d8_2, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_68)(GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538), (s32) value->f_578, gen_str_0049cb5c, 0, &frame.f_70, 0);
  entry = GT_LOAD_FN(GenVfn_000e87d8_3, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_74)(GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538), result3);
  if (entry != 0)
  {
    entry->f_4 = result3;
  }
  GT_LOAD_FN(GenVfn_000e87d8_1, GT_LOAD_P(GenVt_000e87d8_obj1, ((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538))->f_0)->f_d8)(((GenObj_rem_000e87d8_obj1 *) GT_LOAD_P(GenObj_rem_000e87d8_tmp3, value->f_538)));
  return entry;
}
