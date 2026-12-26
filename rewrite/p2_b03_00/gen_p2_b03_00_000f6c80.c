/* GT PSP EBOOT 0x000f6c80 - leaf helper */
#include "p2_b03_00.h"
Arg0Object_cd63f9 *gen_p2_b03_00_000f6c80(Arg0Object_cd63f9 *object, Arg1Object_a8dd4c *object2, void *object3, float fvalue4)
{
  if (object2->s32_4 == 0)
  {
    if (object2->s32_0 == 0)
    {
      object->u32_0 = 0;
      object->u32_4 = 0;
    }
    else
    {
      FUN_fixa0436c_00101300(object, GT_LOAD_P(void, object2->voidptr_0), gt_u32_from_ptr(object3), fvalue4);
    }
  }
  else
  {
    FUN_fixa0436c_000fef00(object, GT_LOAD_P(void, object2->voidptr_4), object3, fvalue4);
  }
  return object;
}
