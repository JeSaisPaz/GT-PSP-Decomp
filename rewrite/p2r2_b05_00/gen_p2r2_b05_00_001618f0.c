/* GT PSP EBOOT 0x001618f0 - leaf helper */
#include "p2r2_b05_00.h"
void *gen_p2r2_b05_00_001618f0(Arg0Object_5cfe02 *value)
{
  LocalView_p2r2_b05_00_001618f0_tmp *object_ptr;
  void *aux_ptr;
  if (((GT_LOAD_P(LocalView_p2r2_b05_00_001618f0_tmp, value->ptr_20) != 0) && (GT_LOAD_P(LocalView_p2r2_b05_00_001618f0_tmp, value->ptr_20)->s32_4 != 0)) && ((object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001618f0_tmp, value->ptr_20), object_ptr != 0)))
  {
    aux_ptr = 0;
    if (object_ptr->s32_4 != 0)
    {
      aux_ptr = object_ptr;
    }
    object_ptr = FUN_001b94dc(aux_ptr);
    if (object_ptr != 0)
    {
      if ((object_ptr->u32_138 & 0x200) != 0)
      {
        return 0;
      }
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_001618f0_tmp, value->ptr_20);
      if (object_ptr == 0)
      {
        return 0;
      }
      if (object_ptr->s32_4 != 0)
      {
        return object_ptr;
      }
    }
  }
  return 0;
}
