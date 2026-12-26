/* GT PSP EBOOT 0x000d7990 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d7990_op(s8 *object, GenObj_rem_arg1_7ccd7f *object2, GenObj_rem_arg2_db5ef0 *value3)
{
  s8 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  u32 word7;
  GenObj_rem_000d7990_ptr *entry;
  s32 result;
  if (object != 0)
  {
    if ((*object) != (-1))
    {
      result = (*(u32 *) (void *) ((u8 *) value3 + 0xc0)) + ((*object) * 0x2f8);
      gen_callee_158c4a_000e3e94(result, object2->f_8, object2->f_c);
      gen_callee_ee9948_000e3f94(result, object2->f_0, object, object2->f_14);
      entry = ((void *) GT_LOAD_P(GenObj_rem_000d7990_ptr, (*(u32 *) (void *) ((u8 *) value3 + 0x77c)))) + ((*object) * 0x38);
      gen_callee_a875ed_003304e0(((void *) value3) + 0xc8);
      word = *object;
      entry->f_20 = (s32) word;
      entry->f_1c = (*(u32 *) (void *) ((u8 *) value3 + 0xc0)) + (word * 0x2f8);
      entry->f_24 = (*(u32 *) (void *) ((u8 *) value3 + 0x118));
      word2 = object2->f_4;
      word3 = object2->f_8;
      word7 = object2->f_18;
      word4 = object2->f_c;
      word5 = object2->f_10;
      word6 = object2->f_14;
      entry->f_0 = object2->f_0;
      entry->f_4 = word2;
      entry->f_8 = word3;
      GT_STORE_P(entry->f_28_ptr1 , value3);
      entry->f_c = word4;
      entry->f_10 = word5;
      entry->f_14 = word6;
      entry->f_18 = word7;
      entry->f_30 = 0xffffffff;
      entry->f_34 = 0xffffffff;
      entry->f_2c = 0;
      gen_callee_bdf83c_0033057c(((void *) value3) + 0xc8);
      gen_callee_e702e5_000e4a84(result, 0);
      return;
    }
  }
  GT_LOAD_FN(GenVfn_000d7990_1, value3->f_118)(0xffffffff, gt_u32_from_ptr(object2));
  return;
}
