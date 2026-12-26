/* GT PSP EBOOT 0x001b66b0 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b66b0(Arg0Object_c62f3a *value, Arg1Object_d51f99 *value2)
{
  GT_STORE_P(value2->ptr_18 , GT_LOAD_P(Arg1Object_d51f99, value->ptr_44));
  if (GT_LOAD_P(Arg1Object_d51f99, value->ptr_44) != 0)
  {
    GT_STORE_P(GT_LOAD_P(Arg1Object_d51f99, value->ptr_44)->ptr_14 , value2);
  }
  GT_STORE_P(value->ptr_44 , value2);
  return;
}
