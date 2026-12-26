/* GT PSP EBOOT 0x003089b8 - leaf helper */
#include "g2m_b12.h"
void *gen_g2m_b12_003089b8(u32 value, Arg1Object_fa1974 *value2)
{
  Frame_003089b8 frame;
  s64 state;
  void *aux_ptr;
  u32 status;
  s32 mode;
  u32 offset;
  u32 delta;
  u32 flag;
  u32 distance;
  u32 stride;
  LocalView_g2m_b12_003089b8_tmp10 *object_ptr;
  u32 word;
  s64 kind;
  (void) value;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b12_003089b8_tmp10, value2->ptr_8);
  stride = value2->u32_24;
  distance = value2->u32_20;
  state = value2->s64_20;
  flag = value2->u32_2c;
  offset = object_ptr->u32_b8;
  delta = object_ptr->u32_bc;
  word = value2->u32_28;
  if ((((s32) stride) < 0) || ((delta <= stride) && ((stride != delta) || (offset <= distance))))
  {
    label_1:
    value2->u32_4 = 0xf;

    object_ptr = (LocalView_g2m_b12_003089b8_tmp10 *) ((__INTPTR_TYPE__) (-1));
  }
  else
  {
    status = offset - distance;
    if (((delta - stride) == ((u32) (offset < status))) && (status < flag))
    {
      flag = status;
    }
    aux_ptr = (void *) FUN_00308880(value2);
    if (((s32) (__INTPTR_TYPE__) aux_ptr) < 0)
    {
      return aux_ptr;
    }
    if ((distance == 0) && (stride == 0))
    {
      aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_7c);
    }
    else
    {
      aux_ptr = (void *) gt_ptr_from_u32((u32) FUN_003085c0(value2, 0, distance, stride));
      if (((s32) (__INTPTR_TYPE__) aux_ptr) < 0)
      {
        return aux_ptr;
      }
      kind = FUN_0030856c(value2);
      if (kind != state)
      {
        FUN_0030871c(value2);
        FUN_0030871c(value2);
        goto label_1;
      }
      aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_7c);
    }
    object_ptr->u32_c8 = word;
    if (aux_ptr == 0)
    {
      frame.slot_38 = word;
      frame.slot_34 = flag;
      aux_ptr = (void *) FUN_00308650(value2, &frame.slot_38);
    }
    else
      if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      frame.slot_40 = word;
      frame.slot_3c = flag;
      aux_ptr = (void *) FUN_00308508(value2, &frame.slot_40);
      word = value2->u32_4;
      object_ptr = (void *) FUN_003084b8(value2);
      mode = value2->s32_4;
      value2->u32_4 = word;
      if ((((-1) < ((s32) (__INTPTR_TYPE__) aux_ptr)) && (((s32) (__INTPTR_TYPE__) object_ptr) < 0)) && (mode != 2))
      {
        value2->s32_4 = mode;
        aux_ptr = object_ptr;
      }
    }
    else
    {
      value2->u32_4 = 2;
      aux_ptr = (void *) ((__INTPTR_TYPE__) (-1));
    }
    object_ptr = (void *) FUN_91c7_0030871c(value2);
    if ((-1) < ((s32) (__INTPTR_TYPE__) object_ptr))
    {
      return aux_ptr;
    }
    if (((s32) (__INTPTR_TYPE__) aux_ptr) < 0)
    {
      return aux_ptr;
    }
  }
  return object_ptr;
}
