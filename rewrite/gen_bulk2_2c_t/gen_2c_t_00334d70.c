/* GT PSP EBOOT 0x00334d70 - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_00334d70(GenObj_2c_t_arg0_f85c89 *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  (void) value3;
  (void) fvalue4;
  s32 offset;
  GenObj_2c_t_00334d70_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004d6928);
  gen_callee_0044cccc(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x1c);
  gen_callee2_0044cccc(((void *) object) + 0x14);
  entry = GT_LOAD_P(GenObj_2c_t_00334d70_ptr, object->f_10);
  GT_STORE_P(object->f_c , gen_tbl_004d68f8);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), (offset + (-1)) == 0)))
  {
    GT_LOAD_FN(GenVfn_00334d70_1, GT_LOAD_P(GenVt_00334d70_ptr, entry->f_0)->f_4)(entry);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004d5428);
  return;
}
