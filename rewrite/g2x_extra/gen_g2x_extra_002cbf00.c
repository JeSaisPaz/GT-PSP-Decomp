/* GT PSP EBOOT 0x002cbf00 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002cbf00(Arg0Object_359080 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_arru8_004fc480);
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_0051c480);
  object->u32_8 = 0x20000;
  object->u32_c = 0;
  return;
}
