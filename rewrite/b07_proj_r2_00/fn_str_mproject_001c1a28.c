/* GT PSP EBOOT 0x001c1a28 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mproject_001c1a28(Arg0Object_8b7d3d *value, Arg1Object_682b06 *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u32 result;
  LocalView_b07_proj_r2_00_001c1a28_ptr *object_ptr;
  s32 state;
  s32 status;
  if (value3 != '\0')
  {
    object_ptr = GT_LOAD_P(void, object2->voidptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2378);
    }
    GT_LOAD_FN(Vcall_001c1a28_1, GT_LOAD_P(Vtable_001c1a28_ptr, object_ptr->ptr_0)->ptr_154)(object_ptr, value);
  }
  FUN_001c0bb0(object2->s32_0);
  status = value->s32_3c;
  if (status == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  state = object2->s32_0;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a2378);
  }
  result = FUN_00277cc0(state);
  FUN_00279e18(status, result);
  return;
}
