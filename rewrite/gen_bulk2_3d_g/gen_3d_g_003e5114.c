/* GT PSP EBOOT 0x003e5114 - leaf helper */
#include "gen_bulk2_3d_g.h"
#include "../include/gt_fpu.h"

GenObj_3d_g_arg0_dcc0bc *gen_3d_g_003e5114(GenObj_3d_g_arg0_dcc0bc *object, GenObj_3d_g_arg1_900a02 *object2)
{
  GenObj_3d_g_003e5114_ptr *entry;
  GenObj_3d_g_003e5114_ptr2 *entry2;
  u32 word;
  u32 word2;
  u32 word3;
  entry2 = GT_LOAD_P(GenObj_3d_g_003e5114_ptr2, object2->f_0);
  if (entry2 == 0)
  {
    gen_callee_00257b7c(gen_str_0049e878);
  }
  entry = (GenObj_3d_g_003e5114_ptr *) GT_LOAD_FN(GenVfn_003e5114_1, GT_LOAD_P(GenVt_003e5114_ptr2, entry2->f_0)->f_fc)(entry2);
  word2 = entry->f_c;
  word = entry->f_4;
  word3 = entry->f_8;
  object->f_0 = gt_fpu_from_bits(entry->f_0);
  object->f_4 = gt_fpu_from_bits(word);
  object->f_8 = gt_fpu_from_bits(word3);
  object->f_c = gt_fpu_from_bits(word2);
  return object;
}
