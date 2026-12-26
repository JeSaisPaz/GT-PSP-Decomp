/* GT PSP EBOOT 0x00040b58 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00040b58(GenObj_front_04_arg0_887f24 *object)
{
  GenObj_front_04_00040b58_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004b9788);
  entry = (void *) GT_LOAD_P(void, object->f_18_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00040b58_1, GT_LOAD_P(GenVt_00040b58_ptr, entry->f_0)->f_0)(entry, object->f_14);
    object->f_18 = 0;
    object->f_14 = 0;
  }
  return gen_callee_cf9bd4_002740b0(object);
}
