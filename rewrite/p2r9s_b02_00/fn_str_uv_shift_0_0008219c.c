/* GT PSP EBOOT 0x0008219c - leaf helper */
#include "p2r9s_b02_00.h"
void fn_str_uv_shift_0_0008219c(Arg0Object_932c12 *value, Arg1Object_cd5d40 *value2, u32 value3, u32 value4)
{
  Frame_0008219c frame;
  u16 result;
  LocalView_p2r9s_b02_00_0008219c_tmp *object_ptr;
  LocalView_p2r9s_b02_00_0008219c_tmp2 *item_ptr;
  void *aux_ptr;
  LocalView_p2r9s_b02_00_0008219c_ptr *node_ptr;
  LocalView_p2r9s_b02_00_0008219c_tmp4 *record_ptr;
  LocalView_p2r9s_b02_00_0008219c_ptr2 *owner_ptr;
  s32 state;
  s8 *temp_ptr;
  LocalView_p2r9s_b02_00_0008219c_ptr4 *target_ptr;
  u32 call_result;
  u32 word;
  s16 status;
  GT_PTR32(u8) *call_ptr;
  u32 out_value;
  s32 mode;
  if ((value->s32_40 != 0) && (value->s32_44 != 0))
  {
    if ((value->s32_78 << 0x13) < 0)
    {
      object_ptr = (void *) FUN_00067120(value3);
      if (object_ptr != 0)
      {
        return;
      }
      object_ptr = (void *) FUN_00067aec(value3);
      if (object_ptr != 0)
      {
        return;
      }
      value->u32_78 = value->u32_78 & 0xffffefff;
    }
    object_ptr = (void *) FUN_000669a0(value4, 3);
    if ((object_ptr != 0) && ((object_ptr->s32_10 << 0x1c) < 0))
    {
      mode = FUN_826d_000669a0(value4, 4);
      FUN_0034a648(value);
      if (mode != 0)
      {
        aux_ptr = (void *) FUN_0006c3ac(mode);
        FUN_0034a9e0(value, aux_ptr);
      }
      mode = FUN_826d_000669a0(value4, 5);
      if (mode != 0)
      {
        if (value->s32_48 == 0)
        {
          FUN_0006b8cc(mode, value4);
        }
        else
        {
          FUN_00080ff4(value, value4);
        }
        node_ptr = (void *) FUN_0006b8d4(mode);
        if (node_ptr != 0)
        {
          record_ptr = (void *) FUN_0006b8dc(mode);
          record_ptr = (LocalView_p2r9s_b02_00_0008219c_tmp4 *) (((u8 *) (((void *) value) + (((s32) ((__INTPTR_TYPE__) record_ptr)) * 6))) + 0x2b0);
          owner_ptr = (void *) FUN_0006b8d4(mode);
          item_ptr = (void *) (&record_ptr->s8_8);
          if ((record_ptr->s8_8 == '\0') && (owner_ptr != 0))
          {
            record_ptr->u8_8 = 1;
            state = GT_LOAD_FN(Vcall_0008219c_1, GT_LOAD_P(Vtable_0008219c_ptr2, owner_ptr->ptr_0)->ptr_40)(owner_ptr);
            if (state < 1)
            {
              state = GT_LOAD_FN(Vcall_0008219c_1, GT_LOAD_P(Vtable_0008219c_ptr2, owner_ptr->ptr_0)->ptr_44)(owner_ptr);
              if (0 < state)
              {
                call_ptr = (void *) gen_tbl_004d9048;
                do
                {
                  temp_ptr = (void *) (GT_LOAD_P(u8, *call_ptr));
                  call_ptr = (GT_PTR32(u8) *) (((u8 *) call_ptr) + 4);
                  if (temp_ptr == 0)
                    break;
                  if ((*temp_ptr) == '\0')
                  {
                    status = record_ptr->s16_a;
                    goto label_1;
                  }
                  result = GT_LOAD_FN(Vcall_0008219c_2, GT_LOAD_P(Vtable_0008219c_ptr2, owner_ptr->ptr_0)->ptr_60)(owner_ptr, temp_ptr);
                  item_ptr->u16_2 = result;
                  item_ptr = (void *) (&item_ptr->u16_2);
                }
                while (call_ptr != ((GT_PTR32(u8) *) (((u8 *) gen_tbl_004d9048) + 8)));
              }
            }
            else
            {
              call_ptr = (void *) gen_tbl_004d9048;
              temp_ptr = GT_LOAD_P(void, gen_ptr_004d9048);
              while (call_ptr = (GT_PTR32(u8) *) (((u8 *) call_ptr) + 4), temp_ptr != 0)
              {
                if ((*temp_ptr) == '\0')
                {
                  status = record_ptr->s16_a;
                  goto label_1;
                }
                result = GT_LOAD_FN(Vcall_0008219c_2, GT_LOAD_P(Vtable_0008219c_ptr2, owner_ptr->ptr_0)->ptr_54)(owner_ptr, temp_ptr);
                item_ptr->u16_2 = result;
                item_ptr = (void *) (&item_ptr->u16_2);
                if (call_ptr == ((GT_PTR32(u8) *) (((u8 *) gen_tbl_004d9048) + 8)))
                  break;
                temp_ptr = (void *) (GT_LOAD_P(u8, *call_ptr));
              }

            }
          }
          status = record_ptr->s16_a;
          label_1:
          if ((-1) < status)
          {
            target_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0008219c_3, GT_LOAD_P(Vtable_0008219c_ptr, node_ptr->ptr_0)->ptr_c4)(node_ptr, 0));
            value->f32_174 = GenBitsF32((u32) target_ptr->u32_0);
            value->f32_178 = GenBitsF32((u32) target_ptr->u32_4);
          }

          if ((-1) < record_ptr->s16_c)
          {
            target_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0008219c_3, GT_LOAD_P(Vtable_0008219c_ptr, node_ptr->ptr_0)->ptr_c4)(node_ptr, 0));
            value->f32_17c = GenBitsF32((u32) target_ptr->u32_0);
            value->f32_180 = GenBitsF32((u32) target_ptr->u32_4);
          }
        }
      }
      FUN_000815a0(value);
      FUN_00081790(value, frame.slot_50);
      value->u32_78 = value->u32_78 & 0xffff7fff;
      value->u32_64 = value->u32_64 & 0xfffffffd;
      if (0 < value->s16_7a)
      {
        FUN_000814dc(value, &frame.slot_44, 0);
        value->u32_64 = value->u32_64 | 2;
        value->f32_5c = GenBitsF32((u32) frame.slot_3c);
        value->f32_54 = GenBitsF32((u32) frame.slot_44);
        value->f32_58 = GenBitsF32((u32) frame.slot_40);
      }
      FUN_00080fe4(value, frame.slot_50);
      word = object_ptr->u32_10;
      call_result = object_ptr->u32_c;
      out_value = call_result & 0xffffeffa;
      call_result = call_result & 0x1005;
      if ((word & 1) != 0)
      {
        FUN_00081f78(value, value2->u32_4, out_value, call_result);
        word = object_ptr->u32_10;
      }
      if (((s32) (word << 0x1e)) < 0)
      {
        FUN_8567_00081f78(value, value2->u32_8, object_ptr->u32_c, 0);
        word = object_ptr->u32_10;
      }
      if (((word & 7) >> 2) != 0)
      {
        FUN_00081f78(value, value2->u32_10, out_value, call_result);
      }
    }
  }
  return;
}
