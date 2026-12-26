/* GT PSP EBOOT 0x00092be0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00092be0(GenObj_front_08_arg0_cfa63f *object)
{
  GenObj_front_08_00092be0_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bdf60);
  gen_callee_d9695e_00318950(((void *) object) + 0xdc);
  entry = (void *) GT_LOAD_P(void, object->f_d4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00092be0_1, GT_LOAD_P(GenVt_00092be0_ptr, entry->f_0)->f_0)(entry, object->f_d0);
    object->f_d4 = 0;
    object->f_d0 = 0;
  }
  gen_callee_d9695e_00318950(((void *) object) + 0x98);
  entry = (void *) GT_LOAD_P(void, object->f_90_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00092be0_1, GT_LOAD_P(GenVt_00092be0_ptr, entry->f_0)->f_0)(entry, object->f_8c);
    object->f_90 = 0;
    object->f_8c = 0;
  }
  gen_callee_9dac56_00094f78(object);
  gen_callee_b738e8_00360654(object);
  return;
}
