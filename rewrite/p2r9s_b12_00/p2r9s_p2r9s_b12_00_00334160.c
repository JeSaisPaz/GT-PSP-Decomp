/* GT PSP EBOOT 0x00334160 - leaf helper */
#include "p2r9s_b12_00.h"
void p2r9s_p2r9s_b12_00_00334160(u32 value, Arg1Object_98f6d5 *value2, u32 value3, u32 value4)
{
  Frame_00334160 frame;
  u16 word;
  u32 result;
  u32 call_result;
  LocalView_p2r9s_b12_00_00334160_tmp3 *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, value2->ptr_4);
  switch (object_ptr->u16_8)
  {
    case 0:
      FUN_003340c4(value, value3, value4, ((void *) object_ptr) + 0xc);
      break;

    case 1:
      result = FUN_00333b34(value);
      p2r9s_p2r9s_b12_00_00334160(value, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, value2->ptr_4)) + 0x14), value3, result);
      p2r9s_p2r9s_b12_00_00334160(value, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, value2->ptr_4)) + 0x1c), result, value4);
      break;

    case 2:
      p2r9s_p2r9s_b12_00_00334160(value, ((void *) object_ptr) + 0x14, value3, value4);
      p2r9s_p2r9s_b12_00_00334160(value, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, value2->ptr_4)) + 0x1c), value3, value4);
      break;

    case 3:
      result = FUN_00333b34(value);
      call_result = FUN_00333b34(value);
      FUN_003340c4(value, value3, result, gen_arru8_005654d4);
      p2r9s_p2r9s_b12_00_00334160(value, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, value2->ptr_4)) + 0x14), result, call_result);
      FUN_003340c4(value, call_result, result, gen_arru8_005654d4);
      FUN_003340c4(value, result, value4, gen_arru8_005654d4);
      break;

    case 4:
      word = object_ptr->u16_a;
      result = FUN_00333b34(value);
      call_result = FUN_00333b34(value);
      GT_STORE_P(frame.slot_34 , (void *) FUN_0035e344(0xc));
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34)->ptr_0 , (void *) gen_tbl_004d53b0);
      ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34))[1] = 0;
      GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34)->u16_8 = 2;
      *((u16 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34)) + 10)) = word;
      ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34))[1] + 1;
      GT_STORE_P(frame.slot_38 , (void *) gen_tbl_004d68e8);
      FUN_003340c4(value, value3, result, &frame.slot_38);
      GT_STORE_P(frame.slot_38 , (void *) gen_tbl_004d68f8);
      if ((GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34) != 0) && ((object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34))[1], (void *) (((void *) object_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) object_ptr) + (-1))) == 0)))
    {
      GT_LOAD_FN(Vcall_00334160_1, GT_LOAD_P(Vtable_00334160_obj1, ((LocalView_p2r9s_b12_00_00334160_obj1 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34))->ptr_0)->ptr_4)(((LocalView_p2r9s_b12_00_00334160_obj1 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_34)));
    }
      p2r9s_p2r9s_b12_00_00334160(value, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, value2->ptr_4)) + 0x14), result, call_result);
      GT_STORE_P(frame.slot_3c , (void *) FUN_0035e344(0xc));
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c)->ptr_0 , (void *) gen_tbl_004d53b0);
      ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c))[1] = 0;
      GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c)->u16_8 = 3;
      *((u16 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c)) + 10)) = word;
      ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c))[1] + 1;
      GT_STORE_P(frame.slot_40 , (void *) gen_tbl_004d68e8);
      FUN_003340c4(value, call_result, value4, &frame.slot_40);
      GT_STORE_P(frame.slot_40 , (void *) gen_tbl_004d68f8);
      if ((GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c) != 0) && ((object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c))[1], (void *) (((void *) object_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) object_ptr) + (-1))) == 0)))
    {
      GT_LOAD_FN(Vcall_00334160_1, GT_LOAD_P(Vtable_00334160_obj2, ((LocalView_p2r9s_b12_00_00334160_obj2 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c))->ptr_0)->ptr_4)(((LocalView_p2r9s_b12_00_00334160_obj2 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00334160_tmp3, frame.slot_3c)));
    }
      break;

    case 5:
      FUN_003340c4(value, value3, value4, gen_arru8_005654d4);

  }

  return;
}
/* gt-local-literal: compiler-generated switch jump table */
