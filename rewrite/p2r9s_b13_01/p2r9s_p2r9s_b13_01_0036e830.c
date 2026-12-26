/* GT PSP EBOOT 0x0036e830 - leaf helper */
#include "p2r9s_b13_01.h"
u32 *p2r9s_p2r9s_b13_01_0036e830(u32 value, u16 *object2, u16 *object3, u32 *object4)
{
  Frame_0036e830 frame;
  u32 offset;
  u32 delta;
  u32 *aux_ptr;
  u32 index;
  u8 *object3_bytes = (u8 *) object3;
  if ((value & 0xff) == 0x50)
  {
    aux_ptr = (u32 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object3)) + 3U) & 0xfffffffc));
    GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9s_b13_01_NestedView_0036e830_1 *) ((__INTPTR_TYPE__) (*aux_ptr)));
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
  }
  else
  {
    index = value & 0xf;
    if (0xc < index)
    {
      label_1:
      FUN_00373b04();

    }
    switch (index)
    {
      case 0:

      case 3:

      case 0xb:
        offset = (((s32) ((__INTPTR_TYPE__) object3)) + 3U) & 3;
        aux_ptr = (void *) (object3_bytes + 4);
        delta = ((u32) ((__UINTPTR_TYPE__) object3)) & 3;
        GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9s_b13_01_NestedView_0036e830_1 *) ((__INTPTR_TYPE__) (((((*((s32 *) ((object3_bytes + 3U) - offset))) << ((3 - offset) * 8)) | (((u32) gen_arru8_004927c8[index]) & (((u32) (0xffffffffull >> ((offset + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - delta) * 8))))) | ((*((u32 *) (object3_bytes - delta))) >> (delta * 8)))));
        break;

      case 1:
        aux_ptr = (void *) FUN_0036e7a4(object3, frame.slot_30);
        break;

      case 2:
        aux_ptr = (void *) (object3_bytes + 2);
        GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9s_b13_01_NestedView_0036e830_1 *) ((__INTPTR_TYPE__) ((u32) (*object3))));
        break;

      case 4:

      case 0xc:
        offset = (((s32) ((__INTPTR_TYPE__) object3)) + 3U) & 3;
        aux_ptr = (void *) (object3_bytes + 8);
        delta = ((u32) ((__UINTPTR_TYPE__) object3)) & 3;
        GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9s_b13_01_NestedView_0036e830_1 *) ((__INTPTR_TYPE__) (((((*((s32 *) ((object3_bytes + 3U) - offset))) << ((3 - offset) * 8)) | (((u32) ((__UINTPTR_TYPE__) (gen_arru8_004927c8 + index))) & (((u32) (0xffffffffull >> ((offset + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - delta) * 8))))) | ((*((u32 *) (object3_bytes - delta))) >> (delta * 8)))));
        break;

      default:
        goto label_1;

      case 9:
        aux_ptr = (void *) FUN_0036e7d8(object3, frame.slot_30);
        break;

      case 10:
        aux_ptr = (void *) (object3_bytes + 2);
        GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9s_b13_01_NestedView_0036e830_1 *) ((__INTPTR_TYPE__) ((u32) ((s16) (*object3)))));

    }

    if (GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_0036e830_1, frame.slot_30[0]) != 0)
    {
      if ((value & 0x70) == 0x10)
      {
        object2 = object3;
      }
      GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9s_b13_01_NestedView_0036e830_1 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_0036e830_1, frame.slot_30[0])) + (u32) (__UINTPTR_TYPE__) object2))));
      if (((s8) value) < '\0')
      {
        GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9s_b13_01_NestedView_0036e830_1 *) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_0036e830_1, frame.slot_30[0])->u32_0));
      }
    }
  }
  *object4 = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_0036e830_1, frame.slot_30[0]));
  return aux_ptr;
}
/* gt-local-literal: compiler-generated switch jump table */
