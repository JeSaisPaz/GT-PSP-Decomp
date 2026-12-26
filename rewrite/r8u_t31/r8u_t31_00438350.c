/* GT PSP EBOOT 0x00438350 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00438350(GenObj_t31_arg0_2ec64c *value)
{
  u32 offset;
  u32 *handle;
  u32 *handle2;
  u32 *handle3;
  u32 *handle4;
  u32 *handle5;
  handle3 = (u32 *) R8U_P(R8U_P((R8U_A((void *) GT_LOAD_P(void, value->f_4)) + 0x7fU) & 0xffffff80));
  offset = (value->f_c + 0x7fU) & 0xffffff80;
  handle5 = (u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(void, value->f_4)) + R8U_A(GT_LOAD_P(void, value->f_8))));
  handle2 = (u32 *) R8U_P(R8U_P(offset + ((s32) R8U_A(handle3))));
  value->f_14 = 0;
  handle = 0;
  value->f_18_u32 = 0;
  if (R8U_A(handle2) <= R8U_A(handle5))
  {
    handle4 = 0;
    while (1)
    {
      handle = handle3;
      handle3 = handle2;
      *handle = (u32) R8U_A(handle4);
      handle2 = (u32 *) R8U_P(R8U_P(offset + ((s32) R8U_A(handle3))));
      value->f_18 = value->f_18 + 1;
      if (R8U_A(handle5) < R8U_A(handle2))
        break;
      handle4 = handle;
    }

  }
  GT_STORE_P(value->f_10, handle);
  return;
}
