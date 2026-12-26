/* GT PSP EBOOT 0x0035330c - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_0035330c(s32 value, u32 value2, u32 value3)
{
  if (value != 2)
  {
    switch (value2)
    {
      case 0:
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value3 & 0xffffff) | 0x55000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
        return;

      case 1:
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value3 & 0xffffff) | 0x56000000;
        ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (value3 >> 0x18) | 0x58000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
        return;

      case 2:
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value3 & 0xffffff) | 0x55000000;
        ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (value3 & 0xffffff) | 0x56000000;
        ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = (value3 >> 0x18) | 0x58000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 3);
        break;

      case 3:
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value3 & 0xffffff) | 0x54000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
        return;

      case 4:
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value3 & 0xffffff) | 0x57000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
        return;

    }

  }
  return;
}
