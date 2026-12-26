/* GT PSP EBOOT 0x003a3990 - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003a3990(GenObj_38_retry_arg0_68a576 *object)
{
  GenFrame_003a3990 frame;
  volatile u8 gt_stack_pad[16];
  (void) gt_stack_pad[0];
  u8 word;
  s32 offset;
  u32 result;
  GenObj_38_retry_003a3990_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bd918);
  if (((void *) object) == ((u32 *) 0xffffffd8))
  {
    label_1:
    entry = GT_LOAD_P(GenObj_38_retry_003a3990_ptr, object->f_1c);

  }
  else
  {
    if ((((void *) object) + 0x4c) != (((void *) object) + 0x28))
    {
      entry = ((void *) object) + 0x40;
      do
      {
        gen_callee_e5fc40_fixa29531_003a36b8(GT_LOAD_P(GenVt_003a3990_ptr, entry->f_0), entry->f_4, frame.f_2f);
        if (GT_LOAD_P(GenVt_003a3990_ptr, entry->f_0) != 0)
        {
          gen_callee_e6329f_fix6a1f91_00331254(GT_LOAD_P(GenVt_003a3990_ptr, entry->f_0));
        }
        word = entry != (((void *) object) + 0x28);
        entry = ((void *) entry) + (-12);
      }
      while (word);
      goto label_1;
    }
    entry = GT_LOAD_P(GenObj_38_retry_003a3990_ptr, object->f_1c);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bd8e0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      result = object->f_8;
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_003a3990_1, GT_LOAD_P(GenVt_003a3990_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      result = object->f_8;
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_003a3990_1, GT_LOAD_P(GenVt_003a3990_ptr, entry->f_0)->f_c)(entry);
  }
  result = object->f_8;
  label_2:
  gen_callee_026c9a_0038a5d8(result, object->f_c, &frame.f_30);

  if (object->f_8 != 0)
  {
    gen_callee_9c76c8_00331254((s32) ((__INTPTR_TYPE__) object->f_8));
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb518);
  gen_callee_b738e8_00360654(object);
  return;
}
