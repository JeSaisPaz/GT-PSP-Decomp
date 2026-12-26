/* GT PSP EBOOT 0x0036153c - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_0036153c(Arg0Object_96287a *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d81b8);
  FUN_0036134c(object, 0);
  FUN_003613dc(object);
  if (GT_LOAD_P(void, object->voidptr_68) != (((void *) object) + 0x24))
  {
    if (GT_LOAD_P(void, object->voidptr_68) == 0)
    {
      object->u32_68 = 0;
    }
    else
    {
      thunk_FUN_a5ae_00360654(object->u32_68);
      object->u32_68 = 0;
    }
  }
  FUN_0035934c(((void *) object) + 0x6c);
  FUN_00360654(object);
  return;
}
