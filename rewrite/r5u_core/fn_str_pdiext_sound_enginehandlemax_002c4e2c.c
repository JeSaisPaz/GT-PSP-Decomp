/* GT PSP EBOOT 0x002c4e2c - leaf helper */
#include "r5u_core.h"

void fn_str_pdiext_sound_enginehandlemax_002c4e2c(s32 value, s32 value2)
{
  s32 handle;
  u32 *cursor;
  u32 *handle2;
  u8 *cursor2;
  u8 *cursor3;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      cursor3 = r5u_arru8_004fc018;
      cursor = r5u_arru32_004fc008;
      do
      {
        handle2 = cursor + 8;
        r5u_callee_002b54c4(cursor);
        *cursor3 = 0;
        cursor3 = cursor3 + 0x20;
        cursor = handle2;
      }
      while (handle2 != r5u_arru32_004fc108);
      r5u_data_004fc004 = 8;
      GT_STORE_P(r5u_ptr_004fc000 , r5u_arru8_004fc008);
      r5u_callee_00438230(r5u_arru32_004fbfe4, r5u_str_004b08f4, 0x10);
      r5u_callee_00438d4c(r5u_arru32_004fbfc8);
      r5u_callee_003304b0(r5u_arru8_004fbfa0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex(r5u_arru8_004fbfa0);
    r5u_callee_00438d7c(r5u_arru32_004fbfc8);
    r5u_callee_00438284(r5u_arru32_004fbfe4);
    cursor2 = r5u_arru8_004fc0e8;
    do
    {
      r5u_callee_002b5404(cursor2);
      handle = cursor2 != r5u_arru8_004fc008;
      cursor2 = cursor2 + (-0x20);
    }
    while (handle);
  }
  return;
}
