/* GT PSP EBOOT 0x00077768 - leaf helper */
#include "p2r6_b01_00.h"
u32 p2r6_p2r6_b01_00_00077768(Arg0Object_5a2e8e *object, u32 value2)
{
  Frame_00077768 frame;
  s32 offset;
  void *aux_ptr;
  u32 word;
  u32 delta;
  u32 result;
  if (0 < ((s32) object->u32_c))
  {
    delta = 0;
    offset = 0;
    do
    {
      if (((s32) delta) < 0)
      {
        return delta;
      }
      result = 0x18;
      if ((delta == 0x18) || ((result = delta, ((((s32) ((u32 *) object)[offset + 10]) >> (delta & 0x1f)) & 1U) == 0)))
      {
        FUN_000a39ac(&frame.slot_34, 0);
        FUN_000a1820(&frame.slot_34, value2);
        frame.slot_38 = (((u32) ((u16) ((((u32) frame.slot_38) >> 16) & 65535))) << 16) | ((u16) 0x100);
        frame.slot_40 = 0;
        GT_STORE_P(frame.slot_3c , &frame.slot_34);
        aux_ptr = FUN_0009e6e0(object->u32_0, result, &frame.slot_40);
        GT_STORE_P(((GT_PTR32(void) *) object)[(result * 0xe) + 0x18], (void *) aux_ptr);
        FUN_000a3548(&frame.slot_34);
        if (((u32 *) object)[(result * 0xe) + 0x18] == 0)
        {
          return 0xffffffff;
        }
        if (((s32) result) < 0x18)
        {
          ((u32 *) object)[(((s32) result) >> 5) + 10] = ((u32 *) object)[(((s32) result) >> 5) + 10] | (1 << (result & 0x1f));
          word = object->u32_24;
        }
        else
        {
          word = object->u32_24;
        }
        object->u32_24 = (word & 0xc0000000) | (((((s32) (word << 2)) >> 2) + 1U) & 0x3fffffff);
        FUN_0007740c(((u8 *) (((void *) object) + ((result * 0xe) * 4))) + 44, 0, 0);
        frame.slot_40 = gen_data_00485830;
        GT_STORE_P(frame.slot_3c , (u32 *) GT_LOAD_P(void, gen_ptr_00485834));
        frame.slot_38 = gen_data_00485838;
        frame.slot_2c = gen_data_0048582c;
        frame.slot_34 = gen_data_00485824;
        frame.slot_30 = gen_data_00485828;
        GT_LOAD_FN(Vcall_00077768_1, GT_LOAD_P(Vtable_00077768_obj1, ((LocalView_p2r6_b01_00_00077768_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_24)(GT_LOAD_P(void, object->voidptr_0), result, 0, *((u32 *) (((void *) object) + 0x0)));
        GT_LOAD_FN(Vcall_00077768_2, GT_LOAD_P(Vtable_00077768_obj1, ((LocalView_p2r6_b01_00_00077768_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_30)(GT_LOAD_P(void, object->voidptr_0), result, &frame.slot_40, &frame.slot_34, 0, 0, 0, GT_LOAD_P(void, object->voidptr_8));
        FUN_0009d854(gt_fpu_from_bits(frame.slot_30), object->u32_0, result, &frame.slot_40);
        return delta;
      }
      delta = delta + 1;
      offset = ((s32) delta) >> 5;
    }
    while (object->u32_c != delta);
  }
  return 0xffffffff;
}
