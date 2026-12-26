/* GT PSP EBOOT 0x00239bdc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00239bdc(GenObj_save_23_arg0_4a3ad4 *object)
{
  GenObj_save_23_00239bdc_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004cd3b0);
  gen_callee_bce202_00239718(GT_LOAD_P(s32, object->f_14));
  entry = (void *) GT_LOAD_P(void, object->f_18_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00239bdc_1, GT_LOAD_P(GenVt_00239bdc_ptr, entry->f_0)->f_0)(entry, GT_LOAD_P(s32, object->f_14));
    object->f_18 = 0;
    GT_STORE_P(object->f_14 , 0);
  }
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x1c, 4);
}
