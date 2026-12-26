/* GT PSP EBOOT 0x000f1bb8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f1bb8(u32 value, Arg1Object_df7930 *object2, Arg2Object_b0404b *value3)
{
  (void) value;
  value3->u32_104 = 0;
  GT_STORE_P(value3->ptr_108 , GT_LOAD_P(Arg2Object_b0404b, object2->ptr_0));
  if (GT_LOAD_P(Arg2Object_b0404b, object2->ptr_0) != 0)
  {
    GT_STORE_P(GT_LOAD_P(Arg2Object_b0404b, object2->ptr_0)->ptr_104 , value3);
  }
  GT_STORE_P(object2->ptr_0 , value3);
  return;
}
