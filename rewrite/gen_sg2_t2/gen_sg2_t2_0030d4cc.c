/* GT PSP EBOOT 0x0030d4cc - leaf helper */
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

void gen_sg2_t2_0030d4cc(GenObj_sg2_t2_arg0_59f158 *object, GenObj_sg2_t2_arg1_3cbb45 *object2)
{
  u8 word;
  u8 word2;
  s32 state;
  GenFp_0030d4cc_ptr word3;
  state = gen_callee_9fcb95_00309d88(object2);
  if (state == 0)
  {
    return;
  }
  switch (object2->f_7c)
  {
    case 0:

    case 1:
      state = GT_LOAD_FN(GenVfn_0030d4cc_1, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_48)(object, object2);
      if (state == 0)
      goto label_1;
      gen_callee_bc6e5d_0030cb38(object, object2);
      word = 1;
      word2 = 0;
      GT_LOAD_FN(GenVfn_0030d4cc_2, GT_LOAD_P(GenVt_0030d4cc_object2, object2->f_0)->f_1c)(object2);
      goto label_2;

    case 2:

    case 3:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_4c);
      break;

    case 4:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_50);
      break;

    case 5:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_64);
      break;

    case 6:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_54);
      break;

    case 7:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_58);
      break;

    case 8:

    case 9:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_5c);
      break;

    case 10:

    case 0xb:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_60);
      break;

    case 0xc:

    default:
      object2->f_a8 = 2;
      label_1:
    gen_callee_ebd6fa_0030d4a4(object, object2);

      word = 0;
      word2 = 1;
      goto label_2;

    case 0xd:
      word3 = GT_LOAD_FN(GenFp_0030d4cc_ptr, GT_LOAD_P(GenVt_0030d4cc_object, object->f_0)->f_70);

  }

  word = 0;
  (*word3)(object, object2);
  word2 = 1;
  gen_callee_a31209_0030d4a4(object, object2);
  label_2:
  gen_callee_8a61cc_0030a31c(object2);

  gen_callee_209f0e_00330888(((void *) object2) + 4);
  if (object2->f_e9 == '\0')
  {
    if (object2->f_a8 == 0)
      goto label_3;
    state = object2->f_a4;
  }
  else
  {
    state = object2->f_a4;
  }
  if (state != 3)
  {
    if (word)
    {
      gen_callee_e062a9_0030ccc4(object, object2);
      state = object2->f_a8;
    }
    else
    {
      gen_callee_ad2eab_0030d434(object, object2);
      state = object2->f_a8;
    }
    if (state == 0)
    {
      object2->f_a8 = 1;
    }
    word = !word2;
    word2 = 1;
    if (word)
    {
      gen_callee_26241b_0030ca40(object2);
      word2 = 1;
    }
  }
  label_3:
  gen_callee_fc257e_00330b24(((void *) object2) + 4);

  if (word2)
  {
    GT_LOAD_FN(GenVfn_0030d4cc_3, GT_LOAD_P(GenVt_0030d4cc_object2, object2->f_0)->f_24)(object2);
    return;
  }
  return;
}
