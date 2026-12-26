/* GT PSP EBOOT 0x000006ac - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_buildmode_000006ac(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_003195b0(gen_arru32_004dd788, gen_arru8_00493760);
      gen_callee_00319dec(gen_arru32_004dd770, gen_arru8_00564a94, gen_str_00493768, gen_arru8_004dd788);
      gen_callee_003195b0(gen_arru32_004dd760, gen_arru8_00493760);
      gen_callee_00319dec(gen_arru32_004dd748, gen_arru8_00564a94, gen_str_00493774, gen_arru8_004dd760);
      gen_callee_003195b0(gen_arru32_004dd738, gen_arru8_00493784);
      gen_callee_00319dec(gen_arru32_004dd720, gen_arru8_00564a94, gen_str_00493788, gen_arru8_004dd738);
      gen_callee_003195b0(gen_arru32_004dd710, gen_str_004937a0);
      gen_callee_00319dec(gen_arru32_004dd6f8, gen_arru8_00564a94, gen_str_004937ac, gen_arru8_004dd710);
      gen_callee_003195b0(gen_arru32_004dd6e8, gen_str_004937a0);
      gen_callee_00319dec(gen_arru32_004dd6d0, gen_arru8_00564a94, gen_str_004937c0, gen_arru8_004dd6e8);
      gen_callee_003195b0(gen_arru32_004dd6c0, gen_str_004937a0);
      gen_callee_00319dec(gen_arru32_004dd6a8, gen_arru8_00564a94, gen_str_004937d4, gen_arru8_004dd6c0);
      gen_callee_003195b0(gen_arru32_004dd698, gen_str_004937e8);
      gen_callee_00319dec(gen_arru32_004dd680, gen_arru8_00564a94, gen_str_004937f4, gen_arru8_004dd698);
      gen_callee_003195b0(gen_arru32_004dd670, gen_str_004937e8);
      gen_callee_00319dec(gen_arru32_004dd658, gen_arru8_00564a94, gen_str_0049380c, gen_arru8_004dd670);
      gen_callee_003195b0(gen_arru32_004dd648, gen_str_004937e8);
      gen_callee_00319dec(gen_arru32_004dd630, gen_arru8_00564a94, gen_str_00493824, gen_arru8_004dd648);
      gen_callee_003195b0(gen_arru32_004dd620, gen_str_0049383c);
      gen_callee_00319dec(gen_arru32_004dd608, gen_arru8_00564a94, gen_str_00493860, gen_arru8_004dd620);
      gen_callee_003195b0(gen_arru32_004dd5f8, gen_tbl_0049386c);
      gen_callee_00319dec(gen_arru32_004dd5e0, gen_arru8_00564a94, gen_str_00493870, gen_arru8_004dd5f8);
      gen_callee_003195b0(gen_arru32_004dd5d0, gen_tbl_0049386c);
      gen_callee_00319dec(gen_arru32_004dd5b8, gen_arru8_00564a94, gen_str_00493880, gen_arru8_004dd5d0);
      gen_callee_003194dc(gen_arru32_004dd5a8, 2);
      gen_callee_00319dec(gen_arru32_004dd590, gen_arru8_00564a94, gen_str_00493890, gen_arru8_004dd5a8);
      gen_callee_003195b0(gen_arru32_004dd580, gen_arru8_004938a0);
      gen_callee_00319dec(gen_arru32_004dd568, gen_arru8_00564a94, gen_str_004938a4, gen_arru8_004dd580);
      gen_callee_003195b0(gen_arru32_004dd558, gen_arru8_004938b8);
      gen_callee_00319dec(gen_arru32_004dd540, gen_arru8_00564a94, gen_str_004938c0, gen_arru8_004dd558);
      gen_callee_003195b0(gen_arru32_004dd530, gen_tbl_0049386c);
      gen_callee_00319dec(gen_arru32_004dd518, gen_arru8_00564a94, gen_str_004938d0, gen_arru8_004dd530);
      gen_callee_003195b0(gen_arru32_004dd508, gen_arru8_004938e0);
      gen_callee_00319dec(gen_arru32_004dd4f0, gen_arru8_00564a94, gen_str_004938e4, gen_arru8_004dd508);
      gen_callee_003195b0(gen_arru32_004dd4e0, gen_str_004938f4);
      gen_callee_00319dec(gen_arru32_004dd4c8, gen_arru8_00564a94, gen_str_004938fc, gen_arru8_004dd4e0);
      gen_callee_003195b0(gen_arru32_004dd4b8, gen_str_00493910);
      gen_callee_00319dec(gen_arru32_004dd4a0, gen_arru8_00564a94, gen_str_00493918, gen_arru8_004dd4b8);
      gen_callee_003195b0(gen_arru32_004dd490, gen_str_00493928);
      gen_callee_00319dec(gen_arru32_004dd478, gen_arru8_00564a94, gen_str_00493930, gen_arru8_004dd490);
      gen_callee_003195b0(gen_arru32_004dd468, gen_str_0049393c);
      gen_callee_00319dec(gen_arru32_004dd450, gen_arru8_00564a94, gen_str_00493958, gen_arru8_004dd468);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00319e1c(gen_arru8_004dd450);
    gen_callee_00319e1c(gen_arru8_004dd478);
    gen_callee_00319e1c(gen_arru8_004dd4a0);
    gen_callee_00319e1c(gen_arru8_004dd4c8);
    gen_callee_00319e1c(gen_arru8_004dd4f0);
    gen_callee_00319e1c(gen_arru8_004dd518);
    gen_callee_00319e1c(gen_arru8_004dd540);
    gen_callee_00319e1c(gen_arru8_004dd568);
    gen_callee_00319e1c(gen_arru8_004dd590);
    gen_callee_00319e1c(gen_arru8_004dd5b8);
    gen_callee_00319e1c(gen_arru8_004dd5e0);
    gen_callee_00319e1c(gen_arru8_004dd608);
    gen_callee_00319e1c(gen_arru8_004dd630);
    gen_callee_00319e1c(gen_arru8_004dd658);
    gen_callee_00319e1c(gen_arru8_004dd680);
    gen_callee_00319e1c(gen_arru8_004dd6a8);
    gen_callee_00319e1c(gen_arru8_004dd6d0);
    gen_callee_00319e1c(gen_arru8_004dd6f8);
    gen_callee_00319e1c(gen_arru8_004dd720);
    gen_callee_00319e1c(gen_arru8_004dd748);
    gen_callee_00319e1c(gen_arru8_004dd770);
    return;
  }
  return;
}
