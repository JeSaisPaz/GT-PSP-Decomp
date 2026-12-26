/* GT PSP EBOOT 0x000c99c8 - leaf helper */
#include "r2_rem_ops.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000c99c8_op(GenObj_rem_arg0_a346e6 *object, GenObj_rem_arg1_c405bd *object2, s32 value3)
{
  u8 result;
  u16 result2;
  u32 result3;
  s32 offset;
  s32 state;
  u8 result4;
  u8 result5;
  result = GT_LOAD_FN(GenVfn_000c99c8_1, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_8)(object2, object2, gt_ptr_from_u32(value3));
  object->f_1 = result;
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_c)(object2, 0);
  object->f_0 = (object->f_0 & 0xfffffffe) | (result3 & 1);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_10)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_0 = (object->f_0 & 0xfffffffd) | ((result3 & 1) << 1);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_14)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_0 = (object->f_0 & 0xfffffffb) | ((result3 & 1) << 2);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_3c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_0 = (object->f_0 & 0xfffffff7) | ((result3 & 1) << 3);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_40)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_0 = (object->f_0 & 0xffffffef) | ((result3 & 1) << 4);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_44)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_0 = (object->f_0 & 0xffffffdf) | ((result3 & 1) << 5);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_48)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_0 = (object->f_0 & 0xffffffbf) | ((result3 & 1) << 6);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_4c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_0 = (object->f_0 & 0xffffff7f) | ((result3 & 1) << 7);
  result4 = GT_LOAD_FN(GenVfn_000c99c8_1, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_18)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_2 = result4;
  result2 = GT_LOAD_FN(GenVfn_000c99c8_3, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_1c)(object2);
  object->f_4 = result2;
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_20)(object2, 0);
  object->f_8 = result3;
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_24)(object2, 0);
  object->f_c = result3;
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_28)(object2, 0);
  object->f_10 = result3;
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_2c)(object2, 0);
  object->f_14 = result3;
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_30)(object2, 0);
  object->f_18 = result3;
  result3 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c99c8_2_f, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_50)(object2));
  object->f_9c = GenBitsF32((u32) result3);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_54)(object2, 0);
  object->f_a0 = (object->f_a0 & 0xfffffffe) | (result3 & 1);
  result5 = GT_LOAD_FN(GenVfn_000c99c8_1, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_58)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_a1 = result5;
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_5c)(object2, 0);
  object->f_a0 = (object->f_a0 & 0xfffeffff) | ((result3 & 1) << 0x10);
  result3 = GT_LOAD_FN(GenVfn_000c99c8_2, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_60)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_a0 = (object->f_a0 & 0xfffdffff) | ((result3 & 1) << 0x11);
  if (0 < value3)
  {
    offset = 0;
    do
    {
      result3 = GT_LOAD_FN(GenVfn_000c99c8_4, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_34)(object2, offset);
      object->f_1c = result3;
      state = offset + 1;
      result3 = GT_LOAD_FN(GenVfn_000c99c8_4, GT_LOAD_P(GenVt_000c99c8_object2, object2->f_0)->f_38)(object2, offset);
      object->f_5c = result3;
      object = (void *) (&object->f_4);
      offset = state;
    }
    while (value3 != state);
  }
  return;
}
