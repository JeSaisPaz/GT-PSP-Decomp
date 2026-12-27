/* GT PSP EBOOT 0x002f2474 - script interpreter. Opcode byte at pc, operands little-endian. The data stack
 * and the locals share one array; the EBOOT keeps the saved frame and the return address as pointers in
 * it, here they are an index and a script offset so that they fit a word natively. */
#include "p2r9s_b11_00.h"
#include "../include/gt_div.h"
#include "../include/gt_fpu.h"

typedef union { u32 u; s32 i; float f; } Word_002f2474;
typedef u32 (*VcallInt_002f2474)(void *, u32, void *);
typedef float (*VcallFloat_002f2474)(void *, u32, void *);

#define U16_AT(p) ((u32) (p)[0] | ((u32) (p)[1] << 8))
#define S16_AT(p) ((s32) (s16) U16_AT(p))
#define SLOT32(p, off) (*(GT_PTR32(u8) *) (void *) ((u8 *) (p) + (off)))
/* Constant table n (0 or 1) of the object: words at object + 4 and object + 8. */
#define TABLE(v) ((u32 *) (void *) GT_LOAD_P(u8, SLOT32(object, 4 + ((v) >> 15) * 4)) + ((v) & 0x7fff))

void p2r9s_p2r9s_b11_00_002f2474(Arg0Object_90c6e2 *object, s32 value2, Arg2Object_1749f2 *object3)
{
  /* EBOOT keeps this VM operand stack in unwritten stack memory; 0 matches the allowed deterministic choice. */
  /* 276 words as in the EBOOT, the stack starting at the fifth: operands just outside it stay in the array */
  Word_002f2474 frame[276] GT_FRAME_INIT;
  Word_002f2474 *const st = frame + 4;
  u8 *pc = GT_LOAD_P(u8, SLOT32(object, 0)) + value2;
  s32 fp = 0;
  s32 sp = 1;
  s32 steps = 0;

  while (++steps != 10001 && sp >= 0 && sp < 256)
  {
    u8 *next = pc + 1;
    u32 v;

    switch (pc[0])
    {
    case 0x10: st[++sp] = st[fp + S16_AT(pc + 1)]; next = pc + 3; break;
    case 0x11: st[++sp].u = U16_AT(pc + 1) | (U16_AT(pc + 3) << 16); next = pc + 5; break;
    case 0x12: v = U16_AT(pc + 1); st[++sp].u = *TABLE(v); next = pc + 3; break;
    case 0x13: st[fp + S16_AT(pc + 1)] = st[sp--]; next = pc + 3; break;
    case 0x14: v = U16_AT(pc + 1); *TABLE(v) = st[sp--].u; next = pc + 3; break;
    case 0x20: sp += pc[1]; next = pc + 2; break;
    case 0x21: st[sp + 1].i = fp; sp += 2; break;
    case 0x22:
      st[sp - pc[1]].u = (u32) (pc + 4 - GT_LOAD_P(u8, SLOT32(object, 0)));
      fp = sp - pc[1] - 1;
      next = GT_LOAD_P(u8, SLOT32(object, 0)) + U16_AT(pc + 2);
      break;
    case 0x23:
    {
      Word_002f2474 result;
      if (fp == 0)
      {
        return;
      }
      result = st[sp];
      sp = fp - 1;
      st[fp - pc[1] - 1] = result;
      next = GT_LOAD_P(u8, SLOT32(object, 0)) + st[fp + 1].u;
      fp = st[fp].i;
      break;
    }
    case 0x24: next = GT_LOAD_P(u8, SLOT32(object, 0)) + U16_AT(pc + 1); break;
    case 0x25: next = pc + 3 + S16_AT(pc + 1); break;
    case 0x26: next = pc + 3; if (st[sp--].u == 0) next += S16_AT(pc + 1); break;
    case 0x27: next = pc + 3; if (st[sp--].u != 0) next += S16_AT(pc + 1); break;
    case 0x28: sp--; break;

    case 0x30: st[sp - 1].u += st[sp].u; sp--; break;
    case 0x31: st[sp - 1].u -= st[sp].u; sp--; break;
    case 0x32: st[sp - 1].u *= st[sp].u; sp--; break;
    case 0x33: if (st[sp].i != 0) st[sp - 1].i = gt_sdiv(st[sp - 1].i, st[sp].i); sp--; break;
    case 0x34: st[sp - 1].i = GenSrem(st[sp - 1].i, st[sp].i); sp--; break;
    case 0x35: st[sp - 1].u = st[sp - 1].i < st[sp].i; sp--; break;
    case 0x36: st[sp - 1].u = !(st[sp].i < st[sp - 1].i); sp--; break;
    case 0x37: st[sp - 1].u = st[sp].i < st[sp - 1].i; sp--; break;
    case 0x38: st[sp - 1].u = !(st[sp - 1].i < st[sp].i); sp--; break;
    case 0x39: st[sp - 1].u = st[sp - 1].u == st[sp].u; sp--; break;
    case 0x3a: st[sp - 1].u = st[sp - 1].u != st[sp].u; sp--; break;
    case 0x3b: st[sp].u = 0U - st[sp].u; break;
    case 0x3c: st[sp].f = gt_fpu_cvt_s_w(st[sp].i); break;
    case 0x40: st[sp - 1].u &= st[sp].u; sp--; break;
    case 0x41: st[sp - 1].u |= st[sp].u; sp--; break;
    case 0x42: st[sp - 1].u ^= st[sp].u; sp--; break;
    case 0x44: st[sp].u <<= 1; break;
    case 0x45: st[sp].i >>= 1; break;
    case 0x46: st[sp].u = ~st[sp].u; break;

    case 0x80: st[sp - 1].f = GenAddF(st[sp - 1].f, st[sp].f); sp--; break;
    case 0x81: st[sp - 1].f = GenSubF(st[sp - 1].f, st[sp].f); sp--; break;
    case 0x82: st[sp - 1].f = GenMulF(st[sp - 1].f, st[sp].f); sp--; break;
    case 0x83: if (st[sp].f != 0.0f) st[sp - 1].f = GenDivF(st[sp - 1].f, st[sp].f); sp--; break;
    case 0x84: st[sp - 1].f = fn_str_hbinaryreader_0036328c(st[sp - 1].f, st[sp].f); sp--; break;
    case 0x85: st[sp - 1].f = st[sp - 1].f < st[sp].f ? 1.0f : 0.0f; sp--; break;
    case 0x86: st[sp - 1].f = st[sp - 1].f <= st[sp].f ? 1.0f : 0.0f; sp--; break;
    case 0x87: st[sp - 1].f = st[sp].f < st[sp - 1].f ? 1.0f : 0.0f; sp--; break;
    case 0x88: st[sp - 1].f = st[sp].f <= st[sp - 1].f ? 1.0f : 0.0f; sp--; break;
    case 0x89: st[sp - 1].f = st[sp - 1].f == st[sp].f ? 1.0f : 0.0f; sp--; break;
    case 0x8a: st[sp - 1].f = st[sp - 1].f != st[sp].f ? 1.0f : 0.0f; sp--; break;
    case 0x8b: st[sp].f = GenNegF(st[sp].f); break;
    case 0x8c: st[sp].i = gt_fpu_trunc_w(st[sp].f); break;

    case 0xa0:
    {
      float scaled = GenMulF(st[sp].f, 4.656613e-10f);
      st[sp].f = GenMulF(scaled, gt_fpu_cvt_s_w(FUN_00376d4c()));
      break;
    }
    case 0xa1: st[sp].f = FUN_00362524(st[sp].f); break;
    case 0xa2: st[sp].f = FUN_003622c4(st[sp].f); break;
    case 0xa3: st[sp].f = FUN_00362604(st[sp].f); break;
    case 0xa4: st[sp].f = GenSqrtF(st[sp].f); break;
    case 0xa5: st[sp].f = GenAddF(GenMulF(FUN_003622c4(st[sp].f), -0.5f), 0.5f); break;
    case 0xb0: st[sp - 1].f = fn_str_hbinaryreader_00363720(st[sp - 1].f, st[sp].f); sp--; break;
    case 0xb1: st[sp - 1].f = FUN_00362fbc(st[sp - 1].f, st[sp].f); sp--; break;
    case 0xb2:
    {
      float inv = GenDivF(1.0f, st[sp].f);
      float whole = gt_fpu_cvt_s_w(gt_fpu_trunc_w(GenMulF(st[sp - 1].f, inv)));
      st[sp - 1].f = GenMulF(inv, GenSubF(st[sp - 1].f, GenMulF(st[sp].f, whole)));
      sp--;
      break;
    }
    case 0xc0:
    case 0xc1:
    {
      u32 id = U16_AT(pc + 1);
      void *arg;
      u8 *vtbl;

      v = U16_AT(pc + 3);
      sp++;
      next = pc + 5;
      if (object3 == 0)
      {
        st[sp].u = 0;
        break;
      }
      arg = TABLE(v);
      vtbl = GT_LOAD_P(u8, SLOT32(object3, 0));
      if (pc[0] == 0xc0)
      {
        st[sp].u = GT_LOAD_FN(VcallInt_002f2474, *(GT_FNPTR32(VcallInt_002f2474) *) (void *) (vtbl + 8))(object3, id, arg);
      }
      else
      {
        st[sp].f = GT_LOAD_FN(VcallFloat_002f2474, *(GT_FNPTR32(VcallFloat_002f2474) *) (void *) (vtbl + 0xc))(object3, id, arg);
      }
      break;
    }
    default:
      break;
    }
    pc = next;
  }
}
/* gt-local-literal: compiler-generated switch jump table */
