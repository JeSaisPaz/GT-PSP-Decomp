/* GT PSP EBOOT 0x000314ec - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_000314ec(GenVtObj_front02_004b9de8 *object)
{
  gen_callee_0020bdd8(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b9de8);
  GT_STORE_P(object->f_38 , gen_tbl_004b9fb4);
  object->f_78 = 0;
  gen_callee_00025680(((void *) object) + 0x7c, gen_arrs32_004f2ed8);
  object->f_84 = GenBitsF32((u32) 0x40800000);
  object->f_80 = 0;
  object->f_81 = 0;
  return;
}
