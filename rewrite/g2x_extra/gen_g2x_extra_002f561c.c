/* GT PSP EBOOT 0x002f561c - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002f561c(s32 value, s32 value2)
{
  LocalView_g2x_extra_002f561c_ptr *object_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_00543260 = 0x7fffffff;
    object_ptr = (void *) gen_arru32_005431c4;
    gen_data_0054325c = 0x80000000;
    gen_data_00543268 = 0x7fffffff;
    gen_data_00543264 = 0x80000000;
    gen_data_005431c4 = 0;
    while (1)
    {
      object_ptr->u32_4 = 0;
      object_ptr->u32_8 = 0;
      object_ptr->u32_c = 0;
      object_ptr = ((void *) object_ptr) + 0x10;
      if (((void *) object_ptr) == gen_arru32_00543204)
        break;
      object_ptr->u32_0 = 0;
    }

    object_ptr = (void *) gen_arru32_005430f8;
    gen_data_005430f8 = 0;
    while (1)
    {
      object_ptr->u32_4 = 0;
      object_ptr->u32_8 = 0;
      object_ptr = (void *) (&object_ptr->u32_c);
      if (((void *) object_ptr) == gen_arru32_005431b8)
        break;
      object_ptr->u32_0 = 0;
    }

  }
  return;
}
