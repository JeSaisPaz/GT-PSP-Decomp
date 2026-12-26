/* GT PSP EBOOT 0x003be07c - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003be07c(GenObj_38_e_arg0_18fa1b *value)
{
  GenFrame_003be07c frame;
  GenObj_38_e_003be07c_tmp *entry;
  GenObj_38_e_003be07c_ptr *entry2;
  GenObj_38_e_003be07c_tmp2 *entry3;
  void *handle;
  GenObj_38_e_003be07c_ptr2 *entry4;
  entry3 = GT_LOAD_P(GenObj_38_e_003be07c_tmp2, value->f_c);
  entry4 = (void *) (((void *) value) + 0x10);
  if (entry3->f_110 != 0)
  {
    gen_callee_00101a94(entry3, 0);
  }
  gen_callee_003bc750(entry3->f_118_u32, entry3->f_11c, frame.f_30);
  if (entry3->f_118 == 0)
  {
    entry2 = GT_LOAD_P(GenObj_38_e_003be07c_ptr, entry3->f_114);
  }
  else
  {
    gen_callee3_00331254(entry3->f_118);
    entry2 = GT_LOAD_P(GenObj_38_e_003be07c_ptr, entry3->f_114);
  }
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_38_e_003be07c_tmp, entry2->f_4);
    GT_STORE_P(entry2->f_4 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_38_e_003be07c_tmp, entry4->f_0);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003be07c_1, GT_LOAD_P(GenVt_003be07c_ptr, entry2->f_0)->f_8)(entry2);
    entry = GT_LOAD_P(GenObj_38_e_003be07c_tmp, entry2->f_8);
    GT_STORE_P(entry2->f_8 , ((void *) entry) + (-1));
    if (entry != ((void *) 1))
    {
      entry = GT_LOAD_P(GenObj_38_e_003be07c_tmp, entry4->f_0);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003be07c_1, GT_LOAD_P(GenVt_003be07c_ptr, entry2->f_0)->f_c)(entry2);
  }
  entry = GT_LOAD_P(GenObj_38_e_003be07c_tmp, entry4->f_0);
  label_1:
  handle = ((void *) entry) + 0x6c;

  gen_callee_00330888(handle);
  gen_callee2_00328e7c(((void *) entry) + 8, entry3);
  entry3 = gen_callee2_003291a8(((void *) entry) + 8);
  if (entry3 == GT_LOAD_P(void, entry->f_68))
  {
    gen_callee_00330ca0(handle);
  }
  gen_callee_00330b24(handle);
  gen_callee_003baa18(((void *) GT_LOAD_P(GenObj_38_e_003be07c_tmp, entry4->f_0)) + 0x98, entry);
  return;
}
