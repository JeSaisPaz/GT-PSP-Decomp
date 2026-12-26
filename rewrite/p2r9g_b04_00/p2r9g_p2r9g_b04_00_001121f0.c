/* GT PSP EBOOT 0x001121f0 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_001121f0(s32 value, s32 value2)
{
  u8 word;
  s32 offset;
  LocalView_p2r9g_b04_00_001121f0_ptr *object_ptr;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_data_004ee068 = 0xffffffff;
      gen_data_004ee074 = 0;
      gen_data_004ee060 = 0;
      gen_data_004ee06c = 0;
      gen_data_004ee070 = 0;
      gen_data_004ee05c = 0;
      thunk_FUN_003304b0(gen_arru8_004ee094);
      offset = 2;
      do
      {
        word = offset != (-1);
        offset = offset + (-1);
      }
      while (word);
      gen_data_004ee090 = 1.0f;
      object_ptr = (void *) gen_arru32_004ee064;
      gen_data_004ee078 = 0;
      gen_data_004ee07c = 0;
      gen_data_004ee080 = 0;
      gen_data_004ee084 = 0;
      gen_data_004ee088 = 0;
      gen_data_004ee08c = 0;
      gen_data_004ee064 = 0;
      while (object_ptr = (LocalView_p2r9g_b04_00_001121f0_ptr *) (((u8 *) object_ptr) + 1), ((void *) object_ptr) != gen_arru32_004ee068)
      {
        object_ptr->u8_0 = 0;
      }

    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004ee094);
    return;
  }
  return;
}
