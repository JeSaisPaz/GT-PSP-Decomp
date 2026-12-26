/* GT PSP EBOOT 0x00353598 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00353598(s32 value, u32 value2, float *object3)
{
  u32 result;
  if (value != 2)
  {
    switch (value2)
    {
      case 0:
        result = FUN_00353f14(object3);
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (result & 0xffffff) | 0x55000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
        break;

      case 1:
        result = FUN_00353f14(object3);
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (result & 0xffffff) | 0x56000000;
        ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (result >> 0x18) | 0x58000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
        break;

      case 2:
        result = FUN_00353f14(object3);
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (result & 0xffffff) | 0x55000000;
        ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (result & 0xffffff) | 0x56000000;
        ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = (result >> 0x18) | 0x58000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 3);
        break;

      case 3:
        result = FUN_00353f14(object3);
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (result & 0xffffff) | 0x54000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
        break;

      case 4:
        result = FUN_00353f14(object3);
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (result & 0xffffff) | 0x57000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
        break;

      case 5:

      case 6:

      case 7:

      case 8:

      case 9:

      case 10:
        break;

      case 0xb:
        *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (gt_fpu_bits((float) (*((s32 *) object3))) >> 8) | 0x5b000000;
        GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
        break;

      default:
        goto label_1;

    }

  }
  label_1:
  return;

}
