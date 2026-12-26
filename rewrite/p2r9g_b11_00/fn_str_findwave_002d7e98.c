/* GT PSP EBOOT 0x002d7e98 - leaf helper */
#include "p2r9g_b11_00.h"
u8 *fn_str_findwave_002d7e98(u32 value, s32 value2, s32 *object3)
{
  LocalView_p2r9g_b11_00_002d7e98_tmp *object_ptr;
  u8 *aux_ptr;
  object_ptr = (void *) fn_sgxres_002d7278(value, gen_str_0048ce64);
  aux_ptr = 0;
  if (object_ptr != 0)
  {
    if (object3 != 0)
    {
      *object3 = (s32) ((__INTPTR_TYPE__) (((void *) object_ptr) + 0x8c));
    }
    if ((value2 + 1000U) < 0x41)
    {
      aux_ptr = (void *) gen_arru8_004dbb4c;
      gen_data_004dbb5c = value2 + 1000U;
    }
    else
    {
      aux_ptr = 0;
      if (((object_ptr->s32_24 != 0) && ((-1) < value2)) && (value2 <= (object_ptr->s32_30 + (-1))))
      {
        aux_ptr = (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_24)) + (value2 * 0x38)) + 8;
      }
    }
  }
  return aux_ptr;
}
