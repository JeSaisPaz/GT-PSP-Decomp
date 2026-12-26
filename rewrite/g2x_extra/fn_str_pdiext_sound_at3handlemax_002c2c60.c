/* GT PSP EBOOT 0x002c2c60 - leaf helper */
#include "g2x_extra.h"
void fn_str_pdiext_sound_at3handlemax_002c2c60(s32 value, s32 value2)
{
  LocalView_g2x_extra_002c2c60_ptr *object_ptr;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_data_004fbda0 = 0;
      object_ptr = (void *) gen_arru32_004fbd90;
      while (1)
      {
        object_ptr->u32_14 = 0;
        if ((((void *) object_ptr) + 0x1c) == ((void *) (gen_arru32_004fbd90 + 0x2a)))
          break;
        object_ptr->u32_2c = 0;
        object_ptr = ((void *) object_ptr) + 0x1c;
      }

      FUN_00438230(gen_arru32_004fbd74, gen_str_004b0760, 2);
      FUN_004381b4(gen_arru32_004fbd58);
      thunk_FUN_003304b0(gen_arru8_004fbd30);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004fbd30);
    FUN_00438274(gen_arru32_004fbd58);
    FUN_00438284(gen_arru32_004fbd74);
    return;
  }
  return;
}
