/* GT PSP EBOOT 0x0002d648 - leaf helper */
#include "gen_sg2_t2.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 fn_str_onpitout_0002d648(u32 value, GenObj_sg2_t2_arg1_e58bee *object2)
{
  GenFrame_0002d648 frame;
  u8 result;
  u8 result2;
  s32 state;
  u32 result3;
  u32 *handle;
  void *handle2;
  void *handle3;
  u32 result4;
  u32 result5;
  u32 result6;
  (void) value;
  gen_callee_a875ed_003304e0(gen_arru8_004deb64);
  handle2 = 0;
  if ((GT_LOAD_P(void, gen_ptr_004deb60) != 0) && ((handle2 = GT_LOAD_P(void, gen_ptr_004deb60), (*((s32 *) (((void *) GT_LOAD_P(void, gen_ptr_004deb60)) + 4))) == 0)))
  {
    handle2 = 0;
  }
  gen_callee_bdf83c_0033057c(gen_arru8_004deb64);
  if (handle2 != 0)
  {
    gen_callee_a875ed_003304e0(gen_arru8_004deb64);
    handle3 = 0;
    if ((GT_LOAD_P(void, gen_ptr_004deb5c) != 0) && ((handle3 = GT_LOAD_P(void, gen_ptr_004deb5c), (*((s32 *) (((void *) GT_LOAD_P(void, gen_ptr_004deb5c)) + 4))) == 0)))
    {
      handle3 = 0;
    }
    gen_callee_bdf83c_0033057c(gen_arru8_004deb64);
    if (handle3 != 0)
    {
      gen_callee_0f94bd_00294c1c(frame.f_50, 8);
      switch (object2->f_0)
      {
        case 0:
          handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14);
          result = object2->f_9;
          gen_callee_c05ba0_00293a6c(&frame.f_54, object2->f_8);
          if (handle != (&frame.f_54))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_54);
        }
          gen_callee_4d4779_002579ec(&frame.f_54);
          handle = ((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4;
          gen_callee_1d74fb_00293a6c(&frame.f_58, result);
          if (handle != (&frame.f_58))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_58);
        }
          gen_callee_4d4779_002579ec(&frame.f_58);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497200, frame.f_50);
          result3 = 1;
          break;

        case 1:
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049720c, frame.f_50);
          result3 = 1;
          break;

        case 2:
          handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14);
          gen_callee_58c36d_00281b1c(&frame.f_5c, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_5c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_5c);
        }
          gen_callee_4d4779_002579ec(&frame.f_5c);
          handle = ((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4;
          gen_callee_c05ba0_00293a6c(&frame.f_60, object2->f_c_u8);
          if (handle != (&frame.f_60))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_60);
        }
          gen_callee_4d4779_002579ec(&frame.f_60);
          handle = ((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8;
          gen_callee_3c7537_00259ee8(&frame.f_64, 0, *((u32 *) (((void *) object2) + 0x10)), *((u32 *) (((void *) object2) + 0x14)));
          if (handle != (&frame.f_64))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_64);
        }
          gen_callee_4d4779_002579ec(&frame.f_64);
          handle = ((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc;
          gen_callee_efa84e_00381eb8(&frame.f_6c, &object2->f_18, &frame.f_17d);
          gen_callee_90caa8_002692d4(&frame.f_68, &frame.f_6c);
          if (handle != (&frame.f_68))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_68);
        }
          gen_callee_4d4779_002579ec(&frame.f_68);
          if (((GT_LOAD_P(u8, frame.f_6c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_6c) + (-4), 0xffffffff), state < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_6c) + (-0xc), &frame.f_17f);
        }
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497220, frame.f_50);
          result3 = 1;
          break;

        case 3:
          handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14);
          gen_callee_58c36d_00281b1c(&frame.f_70, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_70))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_70);
        }
          gen_callee_4d4779_002579ec(&frame.f_70);
          handle = ((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4;
          gen_callee_c05ba0_00293a6c(&frame.f_74, object2->f_c_u8);
          if (handle != (&frame.f_74))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_74);
        }
          gen_callee_4d4779_002579ec(&frame.f_74);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_3c7537_00259ee8(&frame.f_78, 0, *((u32 *) (((void *) object2) + 0x10)), *((u32 *) (((void *) object2) + 0x14)));
          if (handle != (&frame.f_78))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_78);
        }
          gen_callee_4d4779_002579ec(&frame.f_78);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc);
          gen_callee_efa84e_00381eb8(&frame.f_80, &object2->f_18, &frame.f_17e);
          gen_callee_90caa8_002692d4(&frame.f_7c, &frame.f_80);
          if (handle != (&frame.f_7c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_7c);
        }
          gen_callee_4d4779_002579ec(&frame.f_7c);
          if (((GT_LOAD_P(u8, frame.f_80) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_80) + (-4), 0xffffffff), state < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_80) + (-0xc), &frame.f_180);
        }
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049722c, frame.f_50);
          result3 = 1;
          break;

        case 4:
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497238, frame.f_50);
          result3 = 1;
          break;

        case 5:
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497248, frame.f_50);
          result3 = 1;
          break;

        case 6:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])) + 0x14)));
          gen_callee_bdf974_00283eec(&frame.f_84, GenDivF((float) ((u32) *((u32 *) (((u8 *) object2) + 8))), 1000.0f));
          if (handle != (&frame.f_84))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_84);
        }
          gen_callee_4d4779_002579ec(&frame.f_84);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497258, frame.f_50);
          result3 = 1;
          break;

        case 7:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])) + 0x14)));
          gen_callee_58c36d_00281b1c(&frame.f_88, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_88))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_88);
        }
          gen_callee_4d4779_002579ec(&frame.f_88);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049726c, frame.f_50);
          result3 = 1;
          break;

        case 8:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])) + 0x14)));
          gen_callee_58c36d_00281b1c(&frame.f_8c, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_8c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_8c);
        }
          gen_callee_4d4779_002579ec(&frame.f_8c);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497278, frame.f_50);
          result3 = 1;
          break;

        case 9:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_94, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_94))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_94);
        }
          gen_callee_4d4779_002579ec(&frame.f_94);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497298, frame.f_50);
          result3 = 1;
          break;

        case 10:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_3c7537_00259ee8(&frame.f_90, 0, *((u32 *) (((void *) object2) + 0x8)), *((u32 *) (((void *) object2) + 0xc)));
          if (handle != (&frame.f_90))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_90);
        }
          gen_callee_4d4779_002579ec(&frame.f_90);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049728c, frame.f_50);
          result3 = 1;
          break;

        case 0xb:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_c05ba0_00293a6c(&frame.f_98, object2->f_8);
          if (handle != (&frame.f_98))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_98);
        }
          gen_callee_4d4779_002579ec(&frame.f_98);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_9c, object2->f_c);
          if (handle != (&frame.f_9c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_9c);
        }
          gen_callee_4d4779_002579ec(&frame.f_9c);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004972a8, frame.f_50);
          result3 = 1;
          break;

        case 0xc:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          result3 = object2->f_10;
          result4 = object2->f_c;
          result = object2->f_14_u8;
          gen_callee_58c36d_00281b1c(&frame.f_a0, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_a0))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_a0);
        }
          gen_callee_4d4779_002579ec(&frame.f_a0);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_a4, result3);
          if (handle != (&frame.f_a4))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_a4);
        }
          gen_callee_4d4779_002579ec(&frame.f_a4);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_58c36d_00281b1c(&frame.f_a8, result4);
          if (handle != (&frame.f_a8))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_a8);
        }
          gen_callee_4d4779_002579ec(&frame.f_a8);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc);
          gen_callee_1d74fb_00293a6c(&frame.f_ac, result);
          if (handle != (&frame.f_ac))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_ac);
        }
          gen_callee_4d4779_002579ec(&frame.f_ac);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004972b8, frame.f_50);
          result3 = 1;
          break;

        case 0xd:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          result3 = object2->f_c;
          result = object2->f_10_u8;
          result2 = object2->f_11;
          gen_callee_58c36d_00281b1c(&frame.f_b0, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_b0))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_b0);
        }
          gen_callee_4d4779_002579ec(&frame.f_b0);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_b4, result3);
          if (handle != (&frame.f_b4))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_b4);
        }
          gen_callee_4d4779_002579ec(&frame.f_b4);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_1d74fb_00293a6c(&frame.f_b8, result);
          if (handle != (&frame.f_b8))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_b8);
        }
          gen_callee_4d4779_002579ec(&frame.f_b8);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc);
          gen_callee_1d74fb_00293a6c(&frame.f_bc, result2);
          if (handle != (&frame.f_bc))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_bc);
        }
          gen_callee_4d4779_002579ec(&frame.f_bc);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004972c4, frame.f_50);
          result3 = 1;
          break;

        case 0xe:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          result3 = object2->f_c;
          result4 = object2->f_10;
          gen_callee_58c36d_00281b1c(&frame.f_c0, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_c0))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_c0);
        }
          gen_callee_4d4779_002579ec(&frame.f_c0);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_c4, result3);
          if (handle != (&frame.f_c4))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_c4);
        }
          gen_callee_4d4779_002579ec(&frame.f_c4);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_58c36d_00281b1c(&frame.f_c8, result4);
          if (handle != (&frame.f_c8))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_c8);
        }
          gen_callee_4d4779_002579ec(&frame.f_c8);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004972d0, frame.f_50);
          result3 = 1;
          break;

        case 0xf:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          result3 = object2->f_c;
          gen_callee_58c36d_00281b1c(&frame.f_cc, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_cc))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_cc);
        }
          gen_callee_4d4779_002579ec(&frame.f_cc);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_d0, result3);
          if (handle != (&frame.f_d0))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_d0);
        }
          gen_callee_4d4779_002579ec(&frame.f_d0);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004972dc, frame.f_50);
          result3 = 1;
          break;

        case 0x10:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_d4, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_d4))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_d4);
        }
          gen_callee_4d4779_002579ec(&frame.f_d4);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004972f0, frame.f_50);
          result3 = 1;
          break;

        case 0x11:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_d8, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_d8))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_d8);
        }
          gen_callee_4d4779_002579ec(&frame.f_d8);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497304, frame.f_50);
          result3 = 1;
          break;

        case 0x12:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_dc, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_dc))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_dc);
        }
          gen_callee_4d4779_002579ec(&frame.f_dc);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_e0, object2->f_c);
          if (handle != (&frame.f_e0))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_e0);
        }
          gen_callee_4d4779_002579ec(&frame.f_e0);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_58c36d_00281b1c(&frame.f_e4, object2->f_10);
          if (handle != (&frame.f_e4))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_e4);
        }
          gen_callee_4d4779_002579ec(&frame.f_e4);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc);
          gen_callee_58c36d_00281b1c(&frame.f_e8, object2->f_14);
          if (handle != (&frame.f_e8))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_e8);
        }
          gen_callee_4d4779_002579ec(&frame.f_e8);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049731c, frame.f_50);
          result3 = 1;
          break;

        case 0x13:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          result3 = object2->f_c;
          result4 = object2->f_10;
          result6 = object2->f_14;
          result5 = object2->f_18;
          gen_callee_58c36d_00281b1c(&frame.f_ec, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_ec))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_ec);
        }
          gen_callee_4d4779_002579ec(&frame.f_ec);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_f0, result3);
          if (handle != (&frame.f_f0))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_f0);
        }
          gen_callee_4d4779_002579ec(&frame.f_f0);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_58c36d_00281b1c(&frame.f_f4, result4);
          if (handle != (&frame.f_f4))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_f4);
        }
          gen_callee_4d4779_002579ec(&frame.f_f4);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc);
          gen_callee_2896df_00283eec(&frame.f_f8, GenBitsF32(result6));
          if (handle != (&frame.f_f8))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_f8);
        }
          gen_callee_4d4779_002579ec(&frame.f_f8);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0x10);
          gen_callee_2896df_00283eec(&frame.f_fc, GenBitsF32(result5));
          if (handle != (&frame.f_fc))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_fc);
        }
          gen_callee_4d4779_002579ec(&frame.f_fc);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049732c, frame.f_50);
          result3 = 1;
          break;

        case 0x14:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          result3 = object2->f_c;
          gen_callee_58c36d_00281b1c(&frame.f_100, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_100))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_100);
        }
          gen_callee_4d4779_002579ec(&frame.f_100);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_104, result3);
          if (handle != (&frame.f_104))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_104);
        }
          gen_callee_4d4779_002579ec(&frame.f_104);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497340, frame.f_50);
          result3 = 1;
          break;

        case 0x15:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_879988_0027f160(&frame.f_108, *((u32 *) (((void *) object2) + 0x8)));
          if (handle != (&frame.f_108))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_108);
        }
          gen_callee_4d4779_002579ec(&frame.f_108);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_879988_0027f160(&frame.f_10c, *((u32 *) (((void *) object2) + 0xc)));
          if (handle != (&frame.f_10c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_10c);
        }
          gen_callee_4d4779_002579ec(&frame.f_10c);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049735c, frame.f_50);
          result3 = 1;
          break;

        case 0x16:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_879988_0027f160(&frame.f_110, *((u32 *) (((void *) object2) + 0x8)));
          if (handle != (&frame.f_110))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_110);
        }
          gen_callee_4d4779_002579ec(&frame.f_110);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_879988_0027f160(&frame.f_114, *((u32 *) (((void *) object2) + 0xc)));
          if (handle != (&frame.f_114))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_114);
        }
          gen_callee_4d4779_002579ec(&frame.f_114);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497368, frame.f_50);
          result3 = 1;
          break;

        case 0x17:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_118, object2->f_10);
          if (handle != (&frame.f_118))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_118);
        }
          gen_callee_4d4779_002579ec(&frame.f_118);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_11c, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_11c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_11c);
        }
          gen_callee_4d4779_002579ec(&frame.f_11c);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_58c36d_00281b1c(&frame.f_120, object2->f_c);
          if (handle != (&frame.f_120))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_120);
        }
          gen_callee_4d4779_002579ec(&frame.f_120);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497378, frame.f_50);
          result3 = 1;
          break;

        case 0x18:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_124, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_124))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_124);
        }
          gen_callee_4d4779_002579ec(&frame.f_124);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_128, object2->f_c);
          if (handle != (&frame.f_128))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_128);
        }
          gen_callee_4d4779_002579ec(&frame.f_128);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497390, frame.f_50);
          result3 = 1;
          break;

        case 0x19:
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004973a4, frame.f_50);
          result3 = 1;
          break;

        case 0x1a:
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049741c, frame.f_50);
          result3 = 1;
          break;

        case 0x1b:
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004973b8, frame.f_50);
          result3 = 1;
          break;

        case 0x1c:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_12c, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_12c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_12c);
        }
          gen_callee_4d4779_002579ec(&frame.f_12c);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_130, object2->f_c);
          if (handle != (&frame.f_130))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_130);
        }
          gen_callee_4d4779_002579ec(&frame.f_130);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004973cc, frame.f_50);
          result3 = 1;
          break;

        case 0x1d:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_168, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_168))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_168);
        }
          gen_callee_4d4779_002579ec(&frame.f_168);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_16c, object2->f_c);
          if (handle != (&frame.f_16c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_16c);
        }
          gen_callee_4d4779_002579ec(&frame.f_16c);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_58c36d_00281b1c(&frame.f_170, object2->f_10);
          if (handle != (&frame.f_170))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_170);
        }
          gen_callee_4d4779_002579ec(&frame.f_170);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497440, frame.f_50);
          result3 = 1;
          break;

        case 0x1e:

        case 0x1f:

        case 0x20:
          result3 = 0;
          break;

        case 0x21:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_14c, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_14c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_14c);
        }
          gen_callee_4d4779_002579ec(&frame.f_14c);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004973ec, frame.f_50);
          result3 = 1;
          break;

        case 0x22:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_150, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_150))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_150);
        }
          gen_callee_4d4779_002579ec(&frame.f_150);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004973f4, frame.f_50);
          result3 = 1;
          break;

        case 0x23:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_154, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_154))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_154);
        }
          gen_callee_4d4779_002579ec(&frame.f_154);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497400, frame.f_50);
          result3 = 1;
          break;

        case 0x24:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_58c36d_00281b1c(&frame.f_134, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_134))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_134);
        }
          gen_callee_4d4779_002579ec(&frame.f_134);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_138, object2->f_c);
          if (handle != (&frame.f_138))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_138);
        }
          gen_callee_4d4779_002579ec(&frame.f_138);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_58c36d_00281b1c(&frame.f_13c, object2->f_10);
          if (handle != (&frame.f_13c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_13c);
        }
          gen_callee_4d4779_002579ec(&frame.f_13c);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc);
          gen_callee_58c36d_00281b1c(&frame.f_140, object2->f_14);
          if (handle != (&frame.f_140))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_140);
        }
          gen_callee_4d4779_002579ec(&frame.f_140);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0x10);
          gen_callee_58c36d_00281b1c(&frame.f_144, object2->f_18);
          if (handle != (&frame.f_144))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_144);
        }
          gen_callee_4d4779_002579ec(&frame.f_144);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0x14);
          gen_callee_58c36d_00281b1c(&frame.f_148, object2->f_1c);
          if (handle != (&frame.f_148))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_148);
        }
          gen_callee_4d4779_002579ec(&frame.f_148);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_004973dc, frame.f_50);
          result3 = 1;
          break;

        case 0x25:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          result3 = object2->f_c;
          result = object2->f_10_u8;
          result2 = object2->f_11;
          gen_callee_58c36d_00281b1c(&frame.f_158, *((u32 *) (((u8 *) object2) + 8)));
          if (handle != (&frame.f_158))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_158);
        }
          gen_callee_4d4779_002579ec(&frame.f_158);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_58c36d_00281b1c(&frame.f_15c, result3);
          if (handle != (&frame.f_15c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_15c);
        }
          gen_callee_4d4779_002579ec(&frame.f_15c);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_1d74fb_00293a6c(&frame.f_160, result);
          if (handle != (&frame.f_160))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_160);
        }
          gen_callee_4d4779_002579ec(&frame.f_160);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 0xc);
          gen_callee_1d74fb_00293a6c(&frame.f_164, result2);
          if (handle != (&frame.f_164))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_164);
        }
          gen_callee_4d4779_002579ec(&frame.f_164);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_0049740c, frame.f_50);
          result3 = 1;
          break;

        case 0x26:
          handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((GenObj_sg2_t2_GenObjNest_0002d648_1 *) ((void *) GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0]) + 0x14)))));
          gen_callee_3c7537_00259ee8(&frame.f_174, 0, *((u32 *) (((void *) object2) + 0x8)), *((u32 *) (((void *) object2) + 0xc)));
          if (handle != (&frame.f_174))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_174);
        }
          gen_callee_4d4779_002579ec(&frame.f_174);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 4);
          gen_callee_3c7537_00259ee8(&frame.f_178, 0, *((u32 *) (((void *) object2) + 0x10)), (u32) (*((s32 *) (((void *) object2) + 0x10)) >> 0x1f));
          if (handle != (&frame.f_178))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_178);
        }
          gen_callee_4d4779_002579ec(&frame.f_178);
          handle = (u32 *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_t2_GenObjNest_0002d648_1, frame.f_50[0])->f_14)) + 8);
          gen_callee_3c7537_00259ee8(&frame.f_17c, 0, *((u32 *) (((void *) object2) + 0x14)), (u32) (*((s32 *) (((void *) object2) + 0x14)) >> 0x1f));
          if (handle != (&frame.f_17c))
        {
          gen_callee_a4acde_00257ad8(handle, frame.f_17c);
        }
          gen_callee_4d4779_002579ec(&frame.f_17c);
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497450, frame.f_50);
          result3 = 1;
          break;

        case 0x27:
          gen_callee_d03f72_000294bc(handle2, handle3, gen_str_00497430, frame.f_50);
          result3 = 1;
          break;

        default:
          result3 = 0;

      }

      gen_callee_3403e7_002579ec(frame.f_50);
      return result3;
    }
  }
  return 0;
}
