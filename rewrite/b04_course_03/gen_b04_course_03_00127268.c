/* GT PSP EBOOT 0x00127268 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127268(Arg0Object_f70028 *object, u32 value2, Arg2Object_d105f3 *value3)
{
  Frame_00127268 frame;
  u8 state;
  u8 status;
  u8 mode;
  s32 flag;
  s32 kind;
  u32 result;
  LocalView_b04_course_03_00127268_ptr *object_ptr;
  LocalView_b04_course_03_00127268_ptr2 *item_ptr;
  s8 *aux_ptr;
  LocalView_b04_course_03_00127268_ptr2 *node_ptr;
  GT_STORE_P(frame.slot_40 , ((void *) value3) + 0x2c);
  value3->f32_30 = GenBitsF32((u32) 0x3dcccccd);
  node_ptr = GT_LOAD_P(LocalView_b04_course_03_00127268_ptr2, object->ptr_0);
  aux_ptr = GT_LOAD_P(void, object->voidptr_4);
  frame.slot_3c = value2;
  if (((void *) aux_ptr) != node_ptr)
  {
    item_ptr = node_ptr;
    do
    {
      state = item_ptr->u8_1;
      if (((item_ptr->u8_0 == 0x10) && ((flag = FUN_00127240(state), (-1) < flag))) && (((void *) node_ptr) != aux_ptr))
      {
        status = node_ptr->u8_1;
        object_ptr = (void *) node_ptr;
        while (1)
        {
          mode = object_ptr->u8_0;
          if (((state != status) && ((kind = FUN_00127240(status), flag == kind))) && (mode != '\0'))
          {
            GT_LOAD_P(LocalView_b04_course_03_NestedView_00127268_1, frame.slot_40)->u32_4 = 0x3f000000;
            node_ptr = GT_LOAD_P(LocalView_b04_course_03_00127268_ptr2, object->ptr_0);
            aux_ptr = GT_LOAD_P(void, object->voidptr_4);
            goto label_1;
          }
          if ((((void *) object_ptr) + 2) == aux_ptr)
            break;
          status = object_ptr->u8_3;
          object_ptr = ((void *) object_ptr) + 2;
        }

      }
      item_ptr = ((void *) item_ptr) + 2;
    }
    while (((void *) item_ptr) != aux_ptr);
  }
  label_1:
  if (((void *) node_ptr) != aux_ptr)
  {
    do
    {
      frame.slot_50 = 2;
      frame.slot_4c = 0x20;
      state = node_ptr->u8_0;
      flag = FUN_02d4_0031d590(frame.slot_3c, node_ptr->u8_1);
      if (state == '\x01')
      {
        if (value3->s16_4 == 0)
        {
          result = -((s32) (*((s16 *) (((u8 *) gen_arrs16_004c2338) + (flag * 2)))));
          goto label_2;
        }
      }
      else
      {
        result = (u32) (*((u16 *) (((u8 *) gen_arru16_004c2538) + (flag * 2))));
        label_2:
        FUN_78a9_00126e14(0, &frame.slot_50, value3, state, result, 0);

      }
      node_ptr = ((void *) node_ptr) + 2;
    }
    while (node_ptr != GT_LOAD_P(void, object->voidptr_4));
  }

  return;
}
