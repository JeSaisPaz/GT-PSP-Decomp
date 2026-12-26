/* GT PSP EBOOT 0x00473d1c - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_basic_filebuf_xsgetn_error_r_00473d1c(GenObj_rest19_arg0_fb8d8b *value, u8 *object2, s32 value3, u32 value4, u32 value5, float fvalue6)
{
  u8 word;
  u32 offset;
  s32 offset2;
  u32 word2;
  u8 state;
  s32 offset3;
  u8 *handle;
  u32 word3;
  s32 offset4;
  u32 offset5;
  offset5 = 0;
  state = value->f_8c;
  if (state != '\0')
  {
    if (0 < value3)
    {
      handle = (void *) GT_LOAD_P(void, value->f_8_ptr);
      word = R8U_A(handle) == R8U_A(GT_LOAD_P(void, value->f_4_ptr));
      if (word)
      {
        value3 = value3 + (-1);
        *object2 = *handle;
        object2 = R8U_P(R8U_A((void *) object2) + 1);
        state = value->f_8c;
        value->f_8 = value->f_8 + 1;
      }
      offset5 = (u32) word;
    }
    if (state == '\0')
    {
      offset = value->f_7c;
      goto label_1;
    }
    offset3 = ((u32) (value->f_8 != value->f_4)) + value->f_84;
    value->f_4_u32 = value->f_78_u32;
    value->f_8 = offset3;
    value->f_c_u32 = value->f_88;
    value->f_84 = offset3;
    value->f_8c = 0;
  }
  offset = value->f_7c;
  label_1:
  word3 = value->f_2c;

  offset3 = offset - 1;
  if (offset < 2)
  {
    offset3 = 1;
  }
  if (offset3 < value3)
  {
    if (GT_LOAD_P(void, value->f_90) == 0)
    {
      gen_callee_0bbefe_003569fc();
    }
    offset3 = GT_LOAD_FN(GenVfn_00473d1c_1, GT_LOAD_P(GenVt_00473d1c_obj1, ((GenObj_rest19_00473d1c_obj1 *) GT_LOAD_P(void, value->f_90))->f_0)->f_18)(((GenObj_rest19_00473d1c_obj1 *) GT_LOAD_P(void, value->f_90)), 0, 0, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
    if (((offset3 != 0) && ((word3 & 8) != 0)) && (value->f_82 == '\0'))
    {
      handle = (void *) GT_LOAD_P(void, value->f_8_ptr);
      offset3 = value->f_c - ((s32) R8U_A(handle));
      if (offset3 != 0)
      {
        if (offset3 == 1)
        {
          *object2 = *handle;
          offset2 = value->f_8;
          offset4 = 1;
        }
        else
        {
          gen_callee_50e2f2_00375a88(object2, handle, offset3);
          offset2 = value->f_8;
          offset4 = offset3;
        }
        object2 = R8U_P(R8U_A((void *) object2) + offset4);
        value3 = value3 - offset3;
        offset5 = offset5 + offset3;
        value->f_8 = offset4 + offset2;
      }
      while (1)
      {
        offset3 = gen_callee_a69ea0_fix15e79c_0035d718(R8U_P(R8U_A((void *) value) + 0x24), object2, value3);
        if (offset3 == (-1))
        {
          gen_callee_fad8ae_00356a30(gen_str_004b1d6c);
        }
        if (offset3 == 0)
          break;
        value3 = value3 - offset3;
        offset5 = offset5 + offset3;
        if (value3 == 0)
        {
          offset = value->f_2c;
          goto label_2;
        }
        object2 = R8U_P(R8U_A((void *) object2) + offset3);
      }

      if (value3 != 0)
      {
        word2 = value->f_78_u32;
        value->f_81 = 0;
        value->f_c_u32 = word2;
        value->f_4_u32 = word2;
        value->f_8_u32 = word2;
        value->f_14_u32 = 0;
        value->f_10_u32 = 0;
        value->f_18 = 0;
        return offset5;
      }
      offset = value->f_2c;
      label_2:
      offset3 = value->f_78;

      value->f_4 = offset3;
      value->f_8 = offset3;
      value->f_c = offset3;
      if (((offset & 0x10) == 0) || (value->f_7c < 2))
      {
        value->f_14_u32 = 0;
        value->f_10_u32 = 0;
        value->f_18 = 0;
        value->f_81 = 1;
        return offset5;
      }
      value->f_18 = (offset3 + value->f_7c) + (-1);
      value->f_14 = offset3;
      value->f_10 = offset3;
      value->f_81 = 1;
      return offset5;
    }
  }
  offset3 = gen_callee_9d42ef_0046f27c(value, object2, value3);
  return offset5 + offset3;
}
