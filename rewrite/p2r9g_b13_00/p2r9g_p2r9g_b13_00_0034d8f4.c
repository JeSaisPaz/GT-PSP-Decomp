/* GT PSP EBOOT 0x0034d8f4 - leaf helper */
#include "p2r9g_b13_00.h"
/* Split the command line at value+0x20 into argv: tokens come from the iterator 0x34df38,
   spaces/tabs/CR/LF outside quotes separate arguments, "name=value" splits at '='.
   The line copy, argv and each argument live in stack allocations (the original moves sp). */
u32 p2r9g_p2r9g_b13_00_0034d8f4(Arg0Object_6f8647 *value)
{
  u8 iter[0x28] __attribute__((aligned(8))); /* fp+0: iterator, current position at +0x20 */
  const u8 *span[514];                        /* fp+0x28: (begin, end) pairs */
  const u8 *base = ((const u8 *) value) + 0x20;
  const u8 *pos;
  const u8 *prev = 0;
  const LocalView_p2r9g_b13_00_0034d8f4_tmp *tok;
  s32 skip = (value->s32_18 == 2);
  s32 stride = value->s32_1c - 1;
  s32 idx = -1;
  s32 status = 0;
  s32 n = 0;
  s32 i;
  s32 len;
  u32 quote = 0;
  u32 result;
  s8 c;
  u8 *line;
  GT_PTR32(u8) *argv;

  FUN_0034e238(iter, (void *) base, value->u32_1c, value->u32_14);
  while ((tok = FUN_0034df38(iter)) != 0)
  {
    c = (((u8) tok->s8_c) != 0) ? tok->s8_4 : 0;
    pos = GT_LOAD_P(const u8, *(GT_PTR32(const u8) *) (void *) (iter + 0x20));
    if ((status == 1) && (c == '='))
    {
      span[(n * 2) + 1] = prev;
      n = n + 1;
      span[n * 2] = pos;
      status = 2;
    }
    if (c == '"')
      quote = quote ^ 1;
    if ((quote == 0) && ((c == ' ') || (c == '\t') || (c == '\r') || (c == '\n')))
    {
      if (stride == (value->s32_1c - 1))
        stride = idx;
      if (1 < status)
      {
        span[(n * 2) + 1] = prev;
        n = n + 1;
      }
      span[n * 2] = pos;
      status = 1;
    }
    idx = idx + 1;
    prev = pos;
  }
  if (1 < status)
  {
    span[(n * 2) + 1] = prev;
    n = n + 1;
  }

  len = stride - skip;
  line = __builtin_alloca((u32) ((len + 0x20) & ~0xf));
  FUN_00332018((u32 *) (void *) line, 0, (u32) (len + 2));
  FUN_32b2_00375a88((u32 *) (void *) line, (u32 *) (void *) (base + skip), (u32) (len + 1));
  argv = __builtin_alloca((u32) (((n * 4) + 0x22) & ~0xf));
  *(u32 *) (void *) &argv[n] = 0;
  for (i = 0; i < n; i = i + 1)
  {
    const u8 *b = span[i * 2];
    s32 l = (s32) (span[(i * 2) + 1] - b);
    const u8 *src = b;
    s32 cnt = l;
    u8 *arg = __builtin_alloca((u32) ((l + 0x1f) & ~0xf));
    GT_STORE_P(argv[i], arg);
    if (*(const s8 *) b == '"')
    {
      src = b + 1;
      cnt = l - 2;
    }
    FUN_c4f7_00375a88(arg, (void *) src, (u32) cnt);
    arg[cnt] = 0;
  }

  result = 1;
  switch (value->s32_18)
  {
    case 1:
      if (GT_LOAD_FN(Vcall_0034d8f4_1, value->ptr_4) != 0)
        GT_LOAD_FN(Vcall_0034d8f4_1, value->ptr_4)(value->u32_10, line, argv);
      break;
    case 3:
      if (GT_LOAD_FN(Vcall_0034d8f4_1, value->ptr_4) != 0)
        GT_LOAD_FN(Vcall_0034d8f4_1, value->ptr_4)(value->u32_10, line, argv);
      /* fall through: mode 3 also runs the line callback */
    case 2:
      if (GT_LOAD_FN(Vcall_0034d8f4_2, value->ptr_8) != 0)
        GT_LOAD_FN(Vcall_0034d8f4_2, value->ptr_8)(value->u32_10, line);
      break;
    default:
      if (value->s32_18 < 1)
        result = (value->s32_18 != 0);
      break;
  }
  FUN_0034e284(iter);
  return result;
}
