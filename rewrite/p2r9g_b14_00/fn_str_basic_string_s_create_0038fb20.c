/* GT PSP EBOOT 0x0038fb20 - leaf helper */
#include "p2r9g_b14_00.h"
void *fn_str_basic_string_s_create_0038fb20(s8 *object, s8 *object2)
{
  LocalView_p2r9g_b14_00_0038fb20_tmp *object_ptr;
  s8 *aux_ptr;
  s8 *temp_ptr;
  temp_ptr = (s8 *) ((__INTPTR_TYPE__) 0x3ffffffc);
  aux_ptr = object;
  if (((s8 *) ((__INTPTR_TYPE__) 0x3ffffffc)) < object)
  {
    aux_ptr = (void *) gen_str_0049b670;
    FUN_00356ddc(gt_u32_from_ptr(gen_str_0049b670));
  }
  if ((object2 < aux_ptr) && (aux_ptr < ((s8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object2)) << 1)))))
  {
    object = (s8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object2)) << 1));
  }
  aux_ptr = (void *) (((u8 *) object) + 0xd);
  if ((((void *) (((u8 *) object) + 0x1d)) < ((void *) ((__INTPTR_TYPE__) 0x1001))) || (object <= object2))
  {
    label_1:
    temp_ptr = object;

    object_ptr = 0;
    if (aux_ptr == 0)
      goto label_2;
  }
  else
  {
    object = (void *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) object) + (u32) ((s32) (0x1000 - (((gt_u32_from_ptr((u8 *) object) + 0x1d) & 0xfff)))));
    aux_ptr = (void *) (((u8 *) object) + 0xd);
    if (object <= temp_ptr)
      goto label_1;
    aux_ptr = (s8 *) ((__INTPTR_TYPE__) 0x40000009);
  }
  object_ptr = (void *) FUN_00331da0(aux_ptr);
  label_2:
  GT_STORE_P(object_ptr->ptr_4 , (void *) temp_ptr);

  return object_ptr;
}
