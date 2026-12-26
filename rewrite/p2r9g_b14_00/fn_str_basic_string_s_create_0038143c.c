/* GT PSP EBOOT 0x0038143c - leaf helper */
#include "p2r9g_b14_00.h"
u32 fn_str_basic_string_s_create_0038143c(s8 *object, s8 *object2)
{
  LocalView_p2r9g_b14_00_0038143c_tmp *object_ptr;
  s8 *aux_ptr;
  s8 *temp_ptr;
  temp_ptr = (s8 *) ((__INTPTR_TYPE__) 0x3ffffffc);
  aux_ptr = object;
  if (((s8 *) ((__INTPTR_TYPE__) 0x3ffffffc)) < object)
  {
    aux_ptr = (void *) gen_str_00493b8c;
    FUN_00356ddc(gt_u32_from_ptr(gen_str_00493b8c));
  }
  if ((object2 < aux_ptr) && (aux_ptr < ((s8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object2)) << 1)))))
  {
    object = (s8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object2)) << 1));
  }
  aux_ptr = (void *) (((u8 *) object) + 0xd);
  if ((((s8 *) ((__INTPTR_TYPE__) 0x1000)) < ((s8 *) (((u8 *) object) + 0x1d))) && (object2 < object))
  {
    object = (void *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) object) + (u32) ((s32) (0x1000 - (((gt_u32_from_ptr((u8 *) object) + 0x1d) & 0xfff)))));
    aux_ptr = (void *) (((u8 *) object) + 0xd);
    if (temp_ptr < object)
    {
      aux_ptr = (s8 *) ((__INTPTR_TYPE__) 0x40000009);
      object = temp_ptr;
    }
  }
  object_ptr = (void *) FUN_00257c20(aux_ptr, 4);
  GT_STORE_P(object_ptr->ptr_4 , (void *) object);
  return gt_u32_from_ptr(object_ptr);
}
