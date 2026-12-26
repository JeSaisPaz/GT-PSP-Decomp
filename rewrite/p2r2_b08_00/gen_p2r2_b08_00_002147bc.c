/* GT PSP EBOOT 0x002147bc - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002147bc(Arg0Object_2be698 *object)
{
  FUN_0031e594(object, 0, 0);
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc5f0);
  FUN_0031cba0(((void *) object) + 0x260);
  object->u32_28c = 0;
  object->u32_280 = 0;
  object->u32_284 = 0;
  object->u32_288 = 0;
  return;
}
