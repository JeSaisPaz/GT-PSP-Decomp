/* GT PSP EBOOT 0x001821bc - leaf helper */
#include "p2r9s_b06_00.h"
u32 p2r9s_p2r9s_b06_00_001821bc(Arg0Object_8c1e43 *value, Arg1Object_9eba0d *object2)
{
  Frame_001821bc frame;
  void *aux_ptr;
  u32 result;
  void *temp_ptr;
  void *call_ptr;
  u32 offset;
  u32 *data_ptr;
  s8 *cursor;
  void *work_ptr;
  u32 *state_ptr;
  s8 *value_ptr;
  void *context_ptr;
  cursor = (void *) GT_LOAD_P(void, object2->voidptr_0);
  do
  {
    temp_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
    cursor = (void *) (((u8 *) cursor) + 1);
  }
  while ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\v'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\t'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\r'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\n'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) ' '))) || (temp_ptr == ((void *) ((__INTPTR_TYPE__) '\f'))))))));
  if (temp_ptr == ((void *) ((__INTPTR_TYPE__) '#')))
  {
    do
    {
      call_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (*cursor)));
      cursor = (void *) (((u8 *) cursor) + 1);
    }
    while ((call_ptr == ((void *) ((__INTPTR_TYPE__) 0xb))) || ((call_ptr == ((void *) ((__INTPTR_TYPE__) 9))) || ((call_ptr == ((void *) ((__INTPTR_TYPE__) 0xd))) || ((call_ptr == ((void *) ((__INTPTR_TYPE__) 10))) || ((call_ptr == ((void *) ((__INTPTR_TYPE__) 0x20))) || (call_ptr == ((void *) ((__INTPTR_TYPE__) 0xc))))))));
    if (((u32) (((s32) ((__INTPTR_TYPE__) call_ptr)) - 0x30U)) < 10)
    {
      GT_STORE_P(frame.slot_48 , (void *) gen_arru8_00570fdc);
      while (1)
      {
        context_ptr = (GT_LOAD_P(u8, *((GT_PTR32(u8) *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc))))) + 1;
        if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_48) + (-8)))) < ((u32) ((__UINTPTR_TYPE__) context_ptr))) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_48) + (-4))))))
        {
          FUN_003824ec(&frame.slot_48, context_ptr);
          aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc))));
        }
        else
        {
          aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc))));
        }
        value_ptr = (void *) (((u8 *) cursor) + 1);
        GT_LOAD_P(u8, frame.slot_48)[(__UINTPTR_TYPE__) aux_ptr] = (u8) ((__UINTPTR_TYPE__) ((void *) ((u8 *) ((__INTPTR_TYPE__) ((s8) ((__INTPTR_TYPE__) call_ptr))))));
        *((u32 *) (GT_LOAD_P(u8, frame.slot_48) + (-4))) = 0;
        GT_STORE_P(*((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc))), context_ptr);
        GT_LOAD_P(u8, frame.slot_48)[(__UINTPTR_TYPE__) context_ptr] = 0;
        call_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (*cursor)));
        if (call_ptr == 0)
        {
          state_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));
          if (state_ptr == gen_arru32_00570fd0)
          {
            return 0;
          }
          if (gt_gen_xadd_0035c804((u8 *) (((u8 *) GT_LOAD_P(u8, frame.slot_48)) + (-4)), 0xffffffff) < 1)
          {
            FUN_0038142c(state_ptr, &frame.slot_4d);
            return 0;
          }
          return 0;
        }
        if (9 < ((u32) (((s32) ((__INTPTR_TYPE__) call_ptr)) - 0x30U)))
          break;
        cursor = value_ptr;
      }

      result = FUN_00373bfc(GT_LOAD_P(u8, frame.slot_48));
      state_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));
      value->u32_c = result;
      if (state_ptr == gen_arru32_00570fd0)
        goto label_1;
      if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff) < 1)
      {
        FUN_0038142c(state_ptr, &frame.slot_4d);
        temp_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
        cursor = value_ptr;
      }
      else
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
        cursor = value_ptr;
      }
      while ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\v'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\t'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\r'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) '\n'))) || ((temp_ptr == ((void *) ((__INTPTR_TYPE__) ' '))) || (temp_ptr == ((void *) ((__INTPTR_TYPE__) '\f'))))))))
      {
        value_ptr = cursor + 1;
        label_1:
        temp_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));

        cursor = value_ptr;
      }

      if (temp_ptr == ((void *) ((__INTPTR_TYPE__) '\"')))
      {
        GT_STORE_P(frame.slot_48 , (void *) gen_arru8_00570fdc);
        temp_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
        if (temp_ptr == ((void *) ((__INTPTR_TYPE__) '\0')))
        {
          result = 0;
        }
        else
        {
          do
          {
            if (temp_ptr == ((void *) ((__INTPTR_TYPE__) '\"')))
            {
              FUN_00381eb8(&frame.slot_4c, gen_str_0049f958, &frame.slot_4e);
              offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc)));
              frame.slot_44 = offset;
              context_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_4c) + (-0xc))));
              data_ptr = (void *) frame.slot_40;
              if (offset <= ((u32) ((__UINTPTR_TYPE__) context_ptr)))
              {
                data_ptr = &frame.slot_44;
              }
              GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) ((void *) context_ptr));
              aux_ptr = (void *) FUN_00332170(GT_LOAD_P(u8, frame.slot_48), GT_LOAD_P(u8, frame.slot_4c), *data_ptr);
              call_ptr = (void *) ((__INTPTR_TYPE__) (offset - ((s32) ((__INTPTR_TYPE__) context_ptr))));
              if (aux_ptr != 0)
              {
                call_ptr = aux_ptr;
              }
              if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_4c), gen_arru8_00570fd0))
              {
                FUN_0038142c(GT_LOAD_P(u8, frame.slot_4c) + (-0xc), &frame.slot_4f);
              }
              if (call_ptr == 0)
              {
                FUN_003815e0(&frame.slot_48, ((void *) value) + 4);
              }
              FUN_003815e0(((void *) value) + 8, &frame.slot_48);
              result = 1;
              goto label_2;
            }
            cursor = cursor + 1;
            context_ptr = (void *) ((__INTPTR_TYPE__) ((*((s32 *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc)))) + 1));
            if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_48) + (-8)))) < ((u32) ((__UINTPTR_TYPE__) context_ptr))) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_48) + (-4))))))
            {
              FUN_003824ec(&frame.slot_48, context_ptr);
              call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc))));
            }
            else
            {
              call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc))));
            }
            GT_LOAD_P(u8, frame.slot_48)[(__UINTPTR_TYPE__) call_ptr] = (u8) ((__UINTPTR_TYPE__) ((void *) ((void *) temp_ptr)));
            *((u32 *) (GT_LOAD_P(u8, frame.slot_48) + (-4))) = 0;
            GT_STORE_P(*((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc))), (void *) context_ptr);
            GT_LOAD_P(u8, frame.slot_48)[(__UINTPTR_TYPE__) context_ptr] = 0;
            temp_ptr = (void *) ((__INTPTR_TYPE__) (*cursor));
          }
          while (temp_ptr != ((void *) ((__INTPTR_TYPE__) '\0')));
          result = 0;
        }
        label_2:
        state_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));

        if (state_ptr == gen_arru32_00570fd0)
        {
          return result;
        }
        if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff) < 1)
        {
          FUN_0038142c(state_ptr, &frame.slot_50);
          return result;
        }
        return result;
      }
    }
  }
  return 0;
}
