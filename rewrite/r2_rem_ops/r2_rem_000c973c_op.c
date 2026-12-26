/* GT PSP EBOOT 0x000c973c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c973c_op(GenObj_rem_arg0_45fd48 *object, GenObj_rem_arg1_8e4368 *object2)
{
  u8 result;
  u16 result2;
  u32 result3;
  u32 result4;
  u64 result5;
  u8 result6;
  u8 result7;
  u8 result8;
  u8 result9;
  u64 result10;
  u64 result11;
  u32 result12;
  u32 result13;
  u32 result14;
  u32 result15;
  u32 result16;
  u32 result17;
  u32 result18;
  u32 result19;
  u32 result20;
  u16 result21;
  u16 result22;
  u32 result23;
  u32 result24;
  u32 result25;
  result = GT_LOAD_FN(GenVfn_000c973c_1, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_8)(object2, object2);
  object->f_24 = result;
  result6 = GT_LOAD_FN(GenVfn_000c973c_1, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_c)(object2, 0);
  object->f_25 = result6;
  result7 = GT_LOAD_FN(GenVfn_000c973c_1, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_10)(object2, 0);
  object->f_26 = result7;
  result8 = GT_LOAD_FN(GenVfn_000c973c_1, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_14)(object2, 0);
  object->f_27 = result8;
  result5 = GT_LOAD_FN(GenVfn_000c973c_2, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_38)(object2, 0);
  object->f_0 = result5;
  result9 = GT_LOAD_FN(GenVfn_000c973c_1, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_3c)(object2, 0);
  object->f_34_u8 = result9;
  result3 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_40)(object2, 0, 0);
  object->f_34 = (object->f_34 & 0xfffeffff) | ((result3 & 1) << 0x10);
  result12 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_44)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_34 = (object->f_34 & 0xfffdffff) | ((result12 & 1) << 0x11);
  result13 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_48)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_34 = (object->f_34 & 0xffffe0ff) | ((result13 & 0x1f) << 8);
  result14 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_4c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_34 = (object->f_34 & 0xffffdfff) | ((result14 & 1) << 0xd);
  result2 = GT_LOAD_FN(GenVfn_000c973c_4, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_50)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_28 = result2;
  result21 = GT_LOAD_FN(GenVfn_000c973c_4, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_54)(object2, 0);
  object->f_2a = result21;
  result15 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_58)(object2, 0, 0);
  object->f_34 = (object->f_34 & 0xffffbfff) | ((result15 & 1) << 0xe);
  result10 = GT_LOAD_FN(GenVfn_000c973c_2, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_5c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_8 = result10;
  result22 = GT_LOAD_FN(GenVfn_000c973c_4, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_60)(object2, 0);
  object->f_2c = result22;
  result4 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_64)(object2, 0, 0);
  object->f_18 = result4;
  result16 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_68)(object2, 0, 0);
  object->f_34 = (object->f_34 & 0xfffbffff) | ((result16 & 1) << 0x12);
  result17 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_6c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_34 = (object->f_34 & 0xffff7fff) | ((result17 & 1) << 0xf);
  result18 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_70)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_34 = (object->f_34 & 0xfff7ffff) | ((result18 & 1) << 0x13);
  result19 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_78)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_34 = (object->f_34 & 0xffefffff) | ((result19 & 1) << 0x14);
  result20 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_7c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
  object->f_34 = (object->f_34 & 0xffdfffff) | ((result20 & 1) << 0x15);
  result11 = GT_LOAD_FN(GenVfn_000c973c_2, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_80)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_10 = result11;
  result23 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_84)(object2, 0, 0);
  object->f_38 = result23;
  result24 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_88)(object2, 0, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_3c = result24;
  result25 = GT_LOAD_FN(GenVfn_000c973c_3, GT_LOAD_P(GenVt_000c973c_object2, object2->f_0)->f_74)(object2, 0, 0);
  object->f_30 = result25;
  return;
}
