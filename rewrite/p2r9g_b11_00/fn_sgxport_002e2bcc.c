/* GT PSP EBOOT 0x002e2bcc - leaf helper */
#include "p2r9g_b11_00.h"
LocalView_p2r9g_b11_00_002e2bcc_ptr2 *fn_sgxport_002e2bcc(Arg0Object_e80eb0 *object, s32 value2, u32 value3, void *value4, s32 value5, s32 value6)
{
  float value_f;
  float scale_f;
  LocalView_p2r9g_b11_00_002e2bcc_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002e2bcc_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002e2bcc_ptr2 *node_ptr;
  LocalView_p2r9g_b11_00_002e2bcc_ptr3 *record_ptr;
  s32 current;
  s32 target;
  FUN_002e2e94(object, value3);
  object_ptr = (void *) FUN_002e29a0(value2, value3);
  current = (s32) ((__INTPTR_TYPE__) object_ptr);
  value_f = gen_data_004b2138;
  target = (s32) ((__INTPTR_TYPE__) value4);
  if (value6 != 0)
  {
    target = current + target;
  }
  /* clamp the target per parameter (signed, slti/min in the original) */
  switch (value3)
  {
    case 2:
    case 3:
    case 8:
    case 0xc:
      target = (target < -0x1000) ? -0x1000 : ((target < 0x1000) ? target : 0x1000);
      break;
    case 4:
    case 6:
    case 7:
      target = (target < 0) ? 0 : ((target < 0x1000) ? target : 0x1000);
      break;
    case 5:
      target = ((target + 0x1000) & 0x1fff) - 0x1000;
      break;
    case 9:
    case 10:
      target = (target < 1) ? 1 : ((target < 0x4000) ? target : 0x4000);
      break;
    case 0xb:
      target = (target < -0x1800) ? -0x1800 : ((target < 0x1800) ? target : 0x1800);
      break;
  }
  node_ptr = 0;
  if (current != target)
  {
    if (value5 < 1)
    {
      FUN_002e2920(value2, value3, target);
      node_ptr = 0;
    }
    else
    {
      node_ptr = GT_LOAD_P(void, gen_ptr_0053c9c0);
      if (((s32 *) GT_LOAD_P(void, gen_ptr_0053c9c0))[2] < 0)
      {
        node_ptr = 0;
      }
      if (node_ptr == 0)
      {
        if ((gen_data_004dbb3c & 2) == 0)
        {
          node_ptr = 0;
        }
        else
        {
          fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d908, 0x2ea, gen_str_0048d994);
          node_ptr = 0;
        }
      }
      else
      {
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e2bcc_ptr2, node_ptr->ptr_0);
        node_ptr->s32_10 = value2;
        scale_f = gen_data_004b213c;
        node_ptr->s16_14 = (s16) value3;
        node_ptr->s16_16 = (s16) target;
        node_ptr->s16_18 = (s16) current;
        node_ptr->s32_1c = 0;
        /* +0x20 / +0x24 are floats (swc1): duration and its reciprocal step */
        node_ptr->s32_20 = (s32) gt_fpu_bits(GenMulF(gt_fpu_cvt_s_w(value5), value_f));
        node_ptr->s32_24 = (s32) gt_fpu_bits(GenDivF(scale_f, GenMulF(gt_fpu_cvt_s_w(value5), value_f)));
        if (((void *) record_ptr) != node_ptr)
        {
          GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(Arg0Object_e80eb0, node_ptr->ptr_4));
          item_ptr = (void *) GT_LOAD_P(Arg0Object_e80eb0, node_ptr->ptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) node_ptr);
          GT_STORE_P(item_ptr->ptr_0 , (void *) record_ptr);
          GT_STORE_P(node_ptr->ptr_0 , (void *) node_ptr);
        }
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e2bcc_ptr2, object->ptr_0);
        GT_STORE_P(node_ptr->ptr_4 , (void *) object);
        GT_STORE_P(object_ptr->ptr_4 , (void *) node_ptr);
        GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);
        GT_STORE_P(GT_LOAD_P(Arg0Object_e80eb0, node_ptr->ptr_4)->ptr_0 , (void *) node_ptr);
      }
    }
  }
  return node_ptr;
}
/* gt-local-literal: compiler-generated switch jump table */
