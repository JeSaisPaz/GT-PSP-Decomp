/* GT PSP EBOOT 0x002c5540 - decode format word and forward input. */
#include "r5u_b6.h"

void r5u_b6_002c5540(R5uB6Arg_002c5540 *param, R5uB6In_002c5540 *input)
{
 R5uB6State_002c5540 *state;
 u32 code;
 u32 size_class;
 u32 kind;
 u8 flag;
 state = GT_LOAD_P(R5uB6State_002c5540, input->f_4);
 flag = state->f_34;
 r5u_callee_002b5cb0();
 code = state->f_30;
 size_class = (code >> 16) & 0xff;
 if (size_class == 1)
 {
  kind = 2;
 }
 else
 {
  kind = size_class == 2 ? 0 : 1;
 }
 state->f_0 = kind;
 state->f_8 = (code >> 8) & 0xff;
 state->f_c = code & 0xff;
 r5u_callee_002d172c(state, flag == 0, size_class, code & 0xff, (code >> 8) & 0xff);
 state->f_35 = 1;
 r5u_callee_002b5cfc();
 if (flag != 0)
 {
  GT_LOAD_FN(GtFn_R5uB6Vt_002c5540_f_40, GT_LOAD_P(R5uB6Vt_002c5540, param->f_0)->f_40)(param, input);
 }
}
