/* GT PSP EBOOT 0x0007e030 - leaf helper */
#include "p2r9g_b01_00.h"
void fn_str_base_matrix_0007e030(Arg0Object_d65e2c *value, Arg1Object_4092c2 *value2, s32 value3)
{
  Frame_0007e030 frame;
  u16 result;
  LocalView_p2r9g_b01_00_0007e030_ptr *object_ptr;
  LocalView_p2r9g_b01_00_0007e030_tmp *item_ptr;
  u32 call_result;
  LocalView_p2r9g_b01_00_0007e030_fval *node_ptr;
  LocalView_p2r9g_b01_00_0007e030_tmp3 *record_ptr;
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b01_00_0007e030_tmp4 *owner_ptr;
  float value_f;
  u32 word;
  s32 state;
  /* the seven name words slot_40[0..3], slot_30, slot_2c, slot_28 are one array */
  aux_ptr = (u32 *) frame.slot_40;
  temp_ptr = (u32 *) frame.slot_40;
  if ((value3 != 0) && ((object_ptr = (void *) FUN_0006b8d4(value3), object_ptr != 0)))
  {
    GT_STORE_P(frame.slot_40[2] , (void *) GT_LOAD_P(void, gen_ptr_00485954));
    GT_STORE_P(frame.slot_40[0] , (void *) GT_LOAD_P(void, gen_ptr_0048594c));
    GT_STORE_P(frame.slot_40[1] , (void *) GT_LOAD_P(void, gen_ptr_00485950));
    GT_STORE_P(frame.slot_40[3] , (void *) GT_LOAD_P(void, gen_ptr_00485958));
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_0048595c));
    GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(void, gen_ptr_00485960));
    GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, gen_ptr_00485964));
    state = FUN_0006b8dc(value3);
    item_ptr = (LocalView_p2r9g_b01_00_0007e030_tmp *) (((u8 *) (((void *) value) + (state * 0x26))) + 0x1710);
    owner_ptr = (void *) (&item_ptr->s8_c);
    if (item_ptr->s8_c == '\0')
    {
      state = FUN_0006b8dc(value3);
      item_ptr = (LocalView_p2r9g_b01_00_0007e030_tmp *) (((u8 *) (((void *) value) + (state * 0x26))) + 0x1710);
      record_ptr = (void *) (&item_ptr->s8_c);
      if (item_ptr->s8_c == '\0')
      {
        item_ptr->u8_c = 1;
        state = GT_LOAD_FN(Vcall_0007e030_1, GT_LOAD_P(Vtable_0007e030_ptr, object_ptr->ptr_0)->ptr_40)(object_ptr);
        if (state < 1)
        {
          state = GT_LOAD_FN(Vcall_0007e030_1, GT_LOAD_P(Vtable_0007e030_ptr, object_ptr->ptr_0)->ptr_44)(object_ptr);
          if (0 < state)
          {
            do
            {
              if (((*temp_ptr) == 0) || ((*((u8 *) gt_ptr_from_u32(*temp_ptr))) == '\0'))
                break;
              temp_ptr = temp_ptr + 1;
              result = GT_LOAD_FN(Vcall_0007e030_2, GT_LOAD_P(Vtable_0007e030_ptr, object_ptr->ptr_0)->ptr_60)(object_ptr);
              record_ptr->u16_2 = result;
              record_ptr = (void *) (&record_ptr->u16_2);
            }
            while ((((u32 *) frame.slot_40) + 7) != temp_ptr);
          }
        }
        else
        {
          do
          {
            if (((*aux_ptr) == 0) || ((*((u8 *) gt_ptr_from_u32(*aux_ptr))) == '\0'))
              break;
            aux_ptr = aux_ptr + 1;
            result = GT_LOAD_FN(Vcall_0007e030_2, GT_LOAD_P(Vtable_0007e030_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
            record_ptr->u16_2 = result;
            record_ptr = (void *) (&record_ptr->u16_2);
          }
          while ((((u32 *) frame.slot_40) + 7) != aux_ptr);
        }
      }
    }
    record_ptr = 0;
    item_ptr = (void *) value;
    do
    {
      if ((-1) < owner_ptr->s16_2)
      {
        call_result = GT_LOAD_FN(Vcall_0007e030_3, GT_LOAD_P(Vtable_0007e030_ptr, object_ptr->ptr_0)->ptr_94)(object_ptr);
        node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0007e030_4, GT_LOAD_P(Vtable_0007e030_ptr, object_ptr->ptr_0)->ptr_c4)(object_ptr, 0, (s32) owner_ptr->s16_2));
        switch ((u32) ((__UINTPTR_TYPE__) record_ptr))
        {
          case 0:
            FUN_23e6_0034a9d4(value2, call_result);
            break;

          case 1:
            value->f32_16e4 = value2->f32_30;
            break;

          case 2:
            value->f32_16e4 = node_ptr->f32_4;

          case 3:

          case 4:

          case 5:
            value->u32_16e0 = value->u32_16e0 | 8;
            item_ptr->f32_1018 = GenMulF(node_ptr->f32_0, 0.017453292f);
            value_f = node_ptr->f32_4;
            item_ptr->u32_101c = 0;
            item_ptr->f32_1020 = GenMulF(value_f, 0.017453292f);

        }

      }
      record_ptr = (LocalView_p2r9g_b01_00_0007e030_tmp3 *) (((u8 *) record_ptr) + 1);
      owner_ptr = (LocalView_p2r9g_b01_00_0007e030_tmp4 *) (((u8 *) owner_ptr) + 2);
      item_ptr = (LocalView_p2r9g_b01_00_0007e030_tmp *) (((u8 *) item_ptr) + 0x24);
    }
    while (record_ptr != ((void *) ((__INTPTR_TYPE__) 7)));
  }
  return;
}
/* gt-local-literal: compiler-generated switch jump table */
