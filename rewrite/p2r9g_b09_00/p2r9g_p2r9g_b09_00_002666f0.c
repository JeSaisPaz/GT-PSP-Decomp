/* GT PSP EBOOT 0x002666f0 - leaf helper */
#include "p2r9g_b09_00.h"
s32 *p2r9g_p2r9g_b09_00_002666f0(s32 *object, VtableObject_p2r9g_b09_00_004ac4e8 *object2)
{
  Frame_002666f0 frame;
  s8 state;
  s32 offset;
  u32 result;
  u8 *cursor;
  u32 delta;
  s8 *aux_ptr;
  GT_LOAD_FN(Vcall_002666f0_1, GT_LOAD_P(Vtable_002666f0_object2, object2->ptr_0)->ptr_c)(&frame.slot_3c, object2);
  aux_ptr = (void *) GT_LOAD_P(s8, frame.slot_3c);
  FUN_00381eb8(object, gen_arru8_004ac4cc, frame.slot_3f);
  state = *aux_ptr;
  while (state != '\0')
  {
    switch ((s32) state)
    {
      case 7:
        fn_str_basic_string_append_b681_003ead1c(object, gen_arru8_004ac4d0, 2);
        break;

      case 8:
        fn_str_basic_string_append_6530_003ead1c(object, gen_tbl_004ac4d4, 2);
        break;

      case 9:
        fn_str_basic_string_append_b681_003ead1c(object, gen_arru8_004ac4e4, 2);
        break;

      case 10:
        fn_str_basic_string_append_b681_003ead1c(object, gen_arru8_004ac4dc, 2);
        break;

      case 0xb:
        fn_str_basic_string_append_6530_003ead1c(object, gen_tbl_004ac4e8, 2);
        break;

      case 0xc:
        fn_str_basic_string_append_6530_003ead1c(object, gen_tbl_004ac4d8, 2);
        break;

      case 0xd:
        fn_str_basic_string_append_b681_003ead1c(object, gen_arru8_004ac4e0, 2);
        break;

      default:
        if ((((s32) state) - 0x20U) < 0x5f)
      {
        cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
        delta = (*((s32 *) (cursor + (-0xc)))) + 1;
        if (((*((u32 *) (cursor + (-8)))) < delta) || (0 < (*((s32 *) (cursor + (-4))))))
        {
          FUN_56a5_003824ec(object, delta);
          cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
          offset = *((s32 *) (cursor + (-0xc)));
        }
        else
        {
          offset = *((s32 *) (cursor + (-0xc)));
        }
        *((s8 *) (cursor + offset)) = state;
        cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
        *((u32 *) (cursor + (-4))) = 0;
        *((u32 *) (cursor + (-0xc))) = delta;
        *(cursor + delta) = 0;
      }
      else
      {
        FUN_56fb_0033367c(frame.slot_38, 10, gen_str_004ac4ec, 0, 0, 0);
        result = FUN_192f_00331f60(frame.slot_38);
        fn_str_basic_string_append_66f8_003ead1c(object, frame.slot_38, result);
      }

    }

    aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
    state = *aux_ptr;
  }

  fn_str_basic_string_append_66f8_003ead1c(object, gen_arru8_004ac4cc, 1);
  if ((((s8 *) (((u8 *) GT_LOAD_P(s8, frame.slot_3c)) + (-0xc))) != gen_arrs8_00570fd0) && ((cursor = (void *) FUN_f2d4_0035c804((s8 *) (((u8 *) GT_LOAD_P(s8, frame.slot_3c)) + (-4)), 0xffffffff), ((s32) ((__INTPTR_TYPE__) cursor)) < 1)))
  {
    FUN_0038142c((s8 *) (((u8 *) GT_LOAD_P(s8, frame.slot_3c)) + (-0xc)), &frame.slot_40);
  }
  return object;
}
/* gt-local-literal: compiler-generated switch jump table */
