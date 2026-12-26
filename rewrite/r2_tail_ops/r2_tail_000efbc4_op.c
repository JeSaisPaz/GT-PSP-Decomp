/* GT PSP EBOOT 0x000efbc4 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000efbc4_op(GenObj_t18_arg0_0ccf56 *arg, s32 arg_b, u32 arg_c)
{
  GenFrame_000efbc4 frame;
  u32 slot;
  s32 index;
  u8 *base_ptr;
  s32 index_b;
  float *ref;
  float fvalue;
  GenObj_t18_000efbc4_fval3 *item;
  float *ref_b;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  if ((GT_LOAD_P(GenObj_t18_GenObjNest_000efbc4_1, arg->f_24) != 0) && ((item = ((void *)( frame.f_1044)), (-1) < arg->f_28)))
  {
    arg->f_1b8 = GenBitsF32(((u32)( 0x3f000000)));
    arg->f_1bc = GenBitsF32(((u32)( 0x42c80000)));
    arg->f_1b4 = 0;
    r2_fn_00352a00(1);
    r2_fn_a_003527f4(&frame.f_10d0);
    r2_fn_00352a00(0);
    fvalue = gt_fpu_from_bits(((s32)( arg->f_8)));
    fvalue7 = arg->f_30;
    fvalue6 = arg->f_2c;
    if ((-1) < (s32) gt_fpu_bits(fvalue))
    {
      base_ptr = (u8 *) GT_LOAD_P(void, arg->f_4_ptr);
      item = ((void *)( frame.f_1044));
      do
      {
        index_b = (s32) gt_fpu_bits(fvalue) * 0x40;
        if (((-1) < (((s32)( arg_c)))) && (arg_c != (((*((u32 *) (void *) (base_ptr + index_b))) & 0xffff) >> 0xd)))
        {
          slot = *((u32 *) (void *) (base_ptr + index_b));
          goto label_1;
        }
        r2_fn_p_0035675c(item, base_ptr + index_b + 0x20);
        fvalue5 = item->f_8;
        base_ptr = (u8 *) GT_LOAD_P(void, arg->f_4_ptr);
        if ((GenNegF(fvalue5) <= fvalue7) || (fvalue6 <= GenNegF(fvalue5)))
        {
          label_2:
          slot = *((u32 *) (void *) (base_ptr + index_b));

        }
        else
        {
          fvalue4 = GenDivF(-1.0f, fvalue5);
          fvalue3 = GenMulF(fvalue4, GenMulF(*((float *) (void *) (base_ptr + index_b + 8)), 1.2071068f));
          fvalue2 = GenMulF(fvalue4, GenAddF(GenAddF(GenMulF(item->f_0, frame.f_10cc), GenMulF(item->f_4, frame.f_10bc)), GenMulF(fvalue5, frame.f_10ac)));
          fvalue4 = GenMulF(fvalue4, GenAddF(GenAddF(GenMulF(item->f_0, frame.f_10d0), GenMulF(item->f_4, frame.f_10c0)), GenMulF(fvalue5, frame.f_10b0)));
          fvalue5 = GenMulF(frame.f_10d0, fvalue3);
          fvalue3 = GenMulF(frame.f_10bc, fvalue3);
          if ((2.4142137f <= fvalue5) || ((1.0f <= GenSubF(fvalue4, fvalue5)) || (GenAddF(fvalue4, fvalue5) <= (-1.0f))))
            goto label_2;
          if (GenSubF(fvalue2, fvalue3) < 1.0f)
          {
            if ((-1.0f) < GenAddF(fvalue2, fvalue3))
            {
              item->f_c = fvalue;
              item = (((void *)( item))) + 0x10;
              goto label_2;
            }
            slot = *((u32 *) (void *) (base_ptr + index_b));
          }
          else
          {
            slot = *((u32 *) (void *) (base_ptr + index_b));
          }
        }
        label_1:
        fvalue = gt_fpu_from_bits((((s32)( (slot << 0x13)))) >> 0x13);

      }
      while ((-1) < (s32) gt_fpu_bits(fvalue));
    }
    ref = frame.f_1044;
    index = (((u8 *) item) - ((u8 *) ref)) >> 4;
    if (arg->f_3c != 0x48)
    {
      r2_fn_000ef60c(arg, ref, 0, index - 1);
    }
    r2_fn_0035311c(0x481);
    r2_fn_00354874(0x6f);
    r2_fn_0035477c(0, 6);
    r2_fn_00350fb8(100);
    r2_fn_00350fb8(0x78);
    r2_fn_00354874(0x8002);
    r2_fn_00354874(0x70);
    r2_fn_00350fb8(0x6c);
    r2_fn_00354a74(0);
    r2_fn_00354ad0(1, 1, 1, 1);
    r2_fn_00351aac(0, 1);
    r2_fn_00351aac(2, 0x8000);
    r2_fn_00351aac(1, 0);
    r2_fn_00351aac(5, 1);
    r2_fn_00351aac(6, 1);
    r2_fn_00351aac(4, 1);
    r2_fn_00351aac(3, 1);
    r2_fn_00351b90();
    if ((GT_LOAD_P(GenObj_t18_GenObjNest_000efbc4_1, arg->f_24) == 0) || (arg->f_28 < 0))
    {
      r2_fn_00350fb8(2);
      index_b = arg->f_3c;
    }
    else
    {
      r2_fn_00354874(2);
      r2_fn_002f2ce0(GT_LOAD_P(GenObj_t18_GenObjNest_000efbc4_1, arg->f_24)->f_18 + (arg->f_28 * 0x98), 0);
      index_b = arg->f_3c;
    }
    if (index_b == 0x48)
    {
      r2_fn_003544d0(0x400, 0x302, 1);
    }
    else
    {
      r2_fn_003544d0(0x400, 0x302, 0x303);
    }
    r2_fn_003529a0();
    GT_STORE_P(arg->f_1b0_ptr3 , ((void *)( frame.f_1090)));
    r2_fn_003523c0();
    r2_fn_00352434();
    r2_fn_003527f4(arg->f_1b0);
    r2_fn_00352510();
    if (arg_b == 0)
    {
      if (0 < index)
      {
        index_b = 0;
        ref_b = frame.f_1044 + 3;
        item = ((void *)( ref));
        do
        {
          if (3.0f < (*(((float *)( ((((void *)( ((((void *)( GT_LOAD_P(void, arg->f_4_ptr)))) + ((s32) gt_fpu_bits(*ref_b) * 0x40))))) + 8))))))
          {
            r2_fn_000ef140(arg, ref);
          }
          else
          {
            r2_fn_000ef81c(arg, item);
          }
          index_b = index_b + 1;
          ref = (((void *)( ref))) + 16;
          item = (((void *)( item))) + 0x10;
          ref_b = (((void *)( ref_b))) + 16;
        }
        while (index != index_b);
      }
    }
    else
      if ((arg_b == 1) && (0 < index))
    {
      index_b = 0;
      do
      {
        index_b = index_b + 1;
        r2_fn_000ef140(arg, ref);
        ref = (((void *)( ref))) + 16;
      }
      while (index != index_b);
    }
    r2_fn_00352940();
    r2_fn_00350fb8(0x8002);
    r2_fn_00354a74(1);
    r2_fn_00354874(0x6d);
  }
  return;
}
