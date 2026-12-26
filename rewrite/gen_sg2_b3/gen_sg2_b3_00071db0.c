/* GT PSP EBOOT 0x00071db0 - leaf helper */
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

void gen_sg2_b3_00071db0(GenObj_sg2_b3_arg0_da7a29 *object, GenObj_sg2_b3_arg1_0ff860 *object2)
{
  u8 word;
  GenObj_sg2_b3_00071db0_tmp *entry;
  GenObj_sg2_b3_00071db0_tmp2 *entry2;
  GenObj_sg2_b3_00071db0_ptr *entry3;
  s32 state;
  gen_callee_49bc81_0006730c(object->f_0, GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp2, object2->f_0)->f_30);
  label_1:
  state = gen_callee_6535c2_00067aec(object->f_0);

  if (state == 0)
  {
    entry = (void *) GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp2, object2->f_0);
    if (entry->f_28 != entry->f_2c)
    {
      gen_callee_177d00_00071ad8(object, *((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) object2) + 0x0)))) + 0x28)));
      entry2 = GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp2, object2->f_0);
      word = 1;
      entry = GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp, entry2->f_28);
      do
      {
        GT_STORE_P(entry2->f_28_ptr2 , ((void *) entry) + 1);
        if (word)
        {
          entry2 = GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp2, object2->f_0);
          word = 1;
          if ((*(s8 *) (void *) &GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp, entry2->f_28)->f_0) == '\0')
          {
            word = 0;
          }
        }
        else
        {
          entry2 = GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp2, object2->f_0);
          word = 0;
          if ((*(s8 *) (void *) &GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp, entry2->f_28)->f_0) != '\0')
            goto label_1;
        }
        if (((void *) GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp, entry2->f_28)) == GT_LOAD_P(void, entry2->f_2c_ptr))
          goto label_1;
        entry = GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp, entry2->f_28);
      }
      while (1);
    }
    entry = (GenObj_sg2_b3_00071db0_tmp *) (((u8 *) (((void *) entry) + (((u32) entry->f_25) * 8))) + 0x10);
    entry3 = (void *) GT_LOAD_P(void, entry->f_8_ptr);
    entry->f_4 = 0;
    entry->f_8 = 0;
    if ((entry3 != 0) && ((entry = GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp, entry3->f_4), GT_STORE_P(entry3->f_4_ptr2 , ((void *) entry) + (-1)), entry == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_00071db0_1, GT_LOAD_P(GenVt_00071db0_ptr, entry3->f_0)->f_8)(entry3);
      entry = GT_LOAD_P(GenObj_sg2_b3_00071db0_tmp, entry3->f_8);
      GT_STORE_P(entry3->f_8_ptr2 , ((void *) entry) + (-1));
      if (entry == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_00071db0_1, GT_LOAD_P(GenVt_00071db0_ptr, entry3->f_0)->f_c)(entry3);
      }
    }
    gen_callee_762100_00067b1c(object->f_0);
    if (0 < ((s32) object->f_82c))
    {
      object->f_82c = object->f_82c + (-1);
    }
  }
  return;
}
