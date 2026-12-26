/* GT PSP EBOOT 0x0037b220 - formatted input engine of the C library (behind sscanf, 0x3775d8):
 * reads `file` as `format` says, stores through the words at `args`, returns the number of stored
 * conversions, or -1 when the input ends before the first one. */
#include "p2r9s_b13_01.h"

enum {
  SCAN_BUF = 350,          /* longest number, with its terminator */
  SCAN_LONG = 0x01,        /* l, or D O C S: long or double */
  SCAN_LONG_LONG = 0x02,   /* ll or L */
  SCAN_SHORT = 0x04,
  SCAN_CHAR = 0x08,
  SCAN_SUPPRESS = 0x10,    /* * */
  SCAN_POINTER = 0x20,
  SCAN_NO_SKIP = 0x40,     /* white space counts: c [ */
  SCAN_SIGN_OK = 0x80,
  SCAN_NO_DIGITS = 0x100,
  SCAN_PREFIX_OK = 0x200,  /* integers: 0x may follow */
  SCAN_DOT_OK = 0x200,     /* floats */
  SCAN_NO_ZERO = 0x400,    /* integers: no digit, not even 0, seen */
  SCAN_EXP_OK = 0x400      /* floats */
};
enum { SCAN_KIND_CHAR, SCAN_KIND_SET, SCAN_KIND_STRING, SCAN_KIND_INT, SCAN_KIND_FLOAT };

typedef struct __attribute__((may_alias)) GtScanFile {
  GT_PTR32(u8) next;
  s32 left;
} GtScanFile;

extern u32 gt_scan_refill_003770cc(GtScanFile *file);
extern u32 gt_scan_unget_0037af8c(u32 c, GtScanFile *file);
extern const s8 *gt_scan_set_0037b148(u8 *table, const s8 *format);
extern u32 gt_scan_strtol_00379d9c(void *reent, s8 *text, void *end, u32 base);
extern u32 gt_scan_strtoul_0037a314(void *reent, s8 *text, void *end, u32 base);
extern u64 gt_scan_strtoll_0037a014(void *reent, s8 *text, void *end, u32 base);
extern u64 gt_scan_strtoull_0037a564(void *reent, s8 *text, void *end, u32 base);
extern u64 gt_scan_strtod_00378abc(void *reent, s8 *text, void *end);
extern float gt_scan_narrow_0036dec8(u32 low, u32 high);
extern s32 gt_scan_mbrtowc_0037c874(void *reent, u32 wide, s32 text, u32 length, u32 *state);
extern u32 gt_scan_fread_00374850(void *out, u32 size, u32 count, GtScanFile *file);
extern u32 gt_scan_iswspace_0037c7d4(u32 c);
extern u32 gt_scan_sprintf_00333640(u32 out, u32 format, ...);
extern u8 gt_scan_ctype_00492bd9[];
extern s16 gt_scan_base_fix_00493144[];
extern u8 gt_scan_exp_format_004b2048[];
extern s32 gt_scan_mb_cur_max_004dd1f4;

#define SCAN_IS_SPACE(c) ((gt_scan_ctype_00492bd9[(c)] & 8) != 0)

static __inline__ u32 scan_peek(GtScanFile *file)
{
  return *GT_LOAD_P(u8, file->next);
}

/* Consumes one character. Returns 0 when the input has ended behind it. */
static __inline__ s32 scan_advance(GtScanFile *file)
{
  file->left = file->left - 1;
  if (0 < file->left)
  {
    GT_STORE_P(file->next, GT_LOAD_P(u8, file->next) + 1);
    return 1;
  }
  return gt_scan_refill_003770cc(file) == 0;
}

static __inline__ void *scan_target(u32 **args)
{
  void *target = gt_ptr_from_u32(**args);
  *args = *args + 1;
  return target;
}

s32 p2r9s_p2r9s_b13_01_0037b220(u32 value, VtableObject_p2r9s_b13_01_0049334c *object2, s8 *object3, VtableObject_p2r9s_b13_01_0049334c *object4)
{
  void *reent = gt_ptr_from_u32(value);
  GtScanFile *file = (GtScanFile *) (void *) object2;
  const s8 *format = object3;
  u32 *args = (u32 *) (void *) object4;
  u8 set[256];
  s8 buf[SCAN_BUF];
  u32 state[2];
  s32 assigned = 0;
  s32 consumed = 0;

  for (;;)
  {
    u32 flags = 0;
    u32 width = 0;
    u32 base = 0;
    s32 is_unsigned = 0;
    s32 kind = -1;
    s32 code = *format++;
    s32 more;

    if (code == 0)
      return assigned;
    if (SCAN_IS_SPACE(code & 0xffff))
    {
      while ((0 < file->left || gt_scan_refill_003770cc(file) == 0) && SCAN_IS_SPACE(scan_peek(file)))
      {
        consumed = consumed + 1;
        file->left = file->left - 1;
        GT_STORE_P(file->next, GT_LOAD_P(u8, file->next) + 1);
      }
      continue;
    }
    if (code == '%')
    {
      while (kind < 0)
      {
        code = *format++;
        switch (code)
        {
          case 0:
            return -1;
          case '%':
            goto literal;
          case '*':
            flags |= SCAN_SUPPRESS;
            continue;
          case '0': case '1': case '2': case '3': case '4':
          case '5': case '6': case '7': case '8': case '9':
            width = width * 10 + (u32) (code - '0');
            continue;
          case 'L':
            flags |= SCAN_LONG_LONG;
            continue;
          case 'l':
            if (*format == 'l')
            {
              format = format + 1;
              flags |= SCAN_LONG_LONG;
            }
            else
              flags |= SCAN_LONG;
            continue;
          case 'h':
            if (*format == 'h')
            {
              format = format + 1;
              flags |= SCAN_CHAR;
            }
            else
              flags |= SCAN_SHORT;
            continue;
          case 'n':
            if ((flags & SCAN_SUPPRESS) != 0)
              break;
            if ((flags & SCAN_CHAR) != 0)
              *(u8 *) scan_target(&args) = (u8) consumed;
            else if ((flags & SCAN_SHORT) != 0)
              *(u16 *) scan_target(&args) = (u16) consumed;
            else
            {
              u32 *target = scan_target(&args);
              target[0] = (u32) consumed;
              if ((flags & (SCAN_LONG | SCAN_LONG_LONG)) == SCAN_LONG_LONG)
                target[1] = (u32) (consumed >> 31);
            }
            break;
          case 'C':
            flags |= SCAN_LONG;
            /* fall through */
          case 'c':
            flags |= SCAN_NO_SKIP;
            kind = SCAN_KIND_CHAR;
            break;
          case '[':
            format = gt_scan_set_0037b148(set, format);
            flags |= SCAN_NO_SKIP;
            kind = SCAN_KIND_SET;
            break;
          case 'S':
            flags |= SCAN_LONG;
            /* fall through */
          case 's':
            kind = SCAN_KIND_STRING;
            break;
          case 'E': case 'G': case 'e': case 'f': case 'g':
            kind = SCAN_KIND_FLOAT;
            break;
          case 'i':
            kind = SCAN_KIND_INT;
            break;
          case 'O':
            flags |= SCAN_LONG;
            /* fall through */
          case 'o':
            is_unsigned = 1;
            base = 8;
            kind = SCAN_KIND_INT;
            break;
          case 'u':
            is_unsigned = 1;
            base = 10;
            kind = SCAN_KIND_INT;
            break;
          case 'p':
            flags |= SCAN_POINTER;
            /* fall through */
          case 'X': case 'x':
            flags |= SCAN_PREFIX_OK;
            is_unsigned = 1;
            base = 16;
            kind = SCAN_KIND_INT;
            break;
          case 'D':
            flags |= SCAN_LONG;
            /* fall through */
          case 'd':
            base = 10;
            kind = SCAN_KIND_INT;
            break;
          default:
            /* unknown letter: %d, a capital means long. The original reads its class table with the
               signed character, so codes above 0x7f look in front of it. */
            if ((gt_scan_ctype_00492bd9[code] & 1) != 0)
              flags |= SCAN_LONG;
            base = 10;
            kind = SCAN_KIND_INT;
            break;
        }
        break;
      }
      if (kind < 0)
        continue; /* %n */

      if (file->left < 1 && gt_scan_refill_003770cc(file) != 0)
        goto input_failure;
      if ((flags & SCAN_NO_SKIP) == 0)
      {
        while (SCAN_IS_SPACE(scan_peek(file)))
        {
          consumed = consumed + 1;
          if (!scan_advance(file))
            goto input_failure;
        }
      }
    }
    else
    {
    literal:
      if (file->left < 1 && gt_scan_refill_003770cc(file) != 0)
        goto input_failure;
      if (scan_peek(file) != (u32) (s32) format[-1])
        return assigned;
      file->left = file->left - 1;
      GT_STORE_P(file->next, GT_LOAD_P(u8, file->next) + 1);
      consumed = consumed + 1;
      continue;
    }

    if (kind == SCAN_KIND_CHAR && (flags & SCAN_LONG) == 0)
    {
      if (width == 0)
        width = 1;
      if ((flags & SCAN_SUPPRESS) != 0)
      {
        s32 sum = 0;
        while (file->left < (s32) width)
        {
          s32 part = file->left;
          sum = sum + part;
          width = width - (u32) part;
          GT_STORE_P(file->next, GT_LOAD_P(u8, file->next) + part);
          if (gt_scan_refill_003770cc(file) != 0)
          {
            if (sum == 0)
              goto input_failure;
            width = 0;
            break;
          }
        }
        file->left = file->left - (s32) width;
        GT_STORE_P(file->next, GT_LOAD_P(u8, file->next) + width);
        consumed = consumed + sum + (s32) width;
      }
      else
      {
        /* fread(target, 1, width, file) */
        u32 got = gt_scan_fread_00374850(gt_ptr_from_u32(*args), 1, width, file);
        if (got == 0)
          goto input_failure;
        args = args + 1;
        consumed = consumed + (s32) got;
        assigned = assigned + 1;
      }
    }
    else if (kind == SCAN_KIND_SET || (kind == SCAN_KIND_STRING && (flags & SCAN_LONG) == 0))
    {
      /* width 0 means no limit */
      u8 *out = (flags & SCAN_SUPPRESS) != 0 ? 0 : (u8 *) scan_target(&args);
      u32 count = 0;
      more = 1;
      while (more && (kind == SCAN_KIND_SET ? set[scan_peek(file)] != 0 : !SCAN_IS_SPACE(scan_peek(file))))
      {
        u32 c = scan_peek(file);
        if (out != 0)
          out[count] = (u8) c;
        count = count + 1;
        file->left = file->left - 1;
        GT_STORE_P(file->next, GT_LOAD_P(u8, file->next) + 1);
        if (count == width)
          break;
        more = 0 < file->left || gt_scan_refill_003770cc(file) == 0;
      }
      if (count == 0 && kind == SCAN_KIND_SET)
        return assigned;
      if (out != 0)
      {
        out[count] = 0;
        assigned = assigned + 1;
      }
      consumed = consumed + (s32) count;
    }
    else if (kind == SCAN_KIND_CHAR || kind == SCAN_KIND_STRING)
    {
      /* wide characters: %lc %C %ls %S */
      u16 one;
      u16 *out = (flags & SCAN_SUPPRESS) != 0 ? 0 : (u16 *) scan_target(&args);
      u32 length = 0;
      if (width == 0)
        width = kind == SCAN_KIND_CHAR ? 1 : 0xffffffff;
      one = 0;
      more = 1;
      while (more && width != 0 && (kind == SCAN_KIND_CHAR || !SCAN_IS_SPACE(scan_peek(file))))
      {
        s32 result;
        u16 *wide = out != 0 ? out : &one;
        if ((s32) length == gt_scan_mb_cur_max_004dd1f4)
          goto input_failure;
        buf[length++] = (s8) scan_peek(file);
        file->left = file->left - 1;
        GT_STORE_P(file->next, GT_LOAD_P(u8, file->next) + 1);
        state[0] = 0;
        state[1] = 0;
        result = gt_scan_mbrtowc_0037c874(reent, gt_u32_from_ptr(wide), (s32) gt_u32_from_ptr(buf), length, state);
        if (result == -1)
          goto input_failure;
        if (result == 0)
          *wide = 0;
        if (result != -2)
        {
          if (kind == SCAN_KIND_STRING && gt_scan_iswspace_0037c7d4(*wide) != 0)
          {
            while (length != 0)
              gt_scan_unget_0037af8c((u32) (s32) buf[--length], file);
            break;
          }
          consumed = consumed + (s32) length;
          width = width - 1;
          if (out != 0)
            out = out + 1;
          length = 0;
        }
        if (file->left < 1 && gt_scan_refill_003770cc(file) != 0)
        {
          if (length != 0)
            goto input_failure;
          more = 0;
        }
      }
      if (out != 0)
      {
        if (kind == SCAN_KIND_STRING)
          *out = 0;
        assigned = assigned + 1;
      }
    }
    else if (kind == SCAN_KIND_INT)
    {
      s8 *p = buf;
      if (width - 1 >= SCAN_BUF - 1)
        width = SCAN_BUF - 1;
      flags |= SCAN_SIGN_OK | SCAN_NO_DIGITS | SCAN_NO_ZERO;
      for (; width != 0; width = width - 1)
      {
        u32 c = scan_peek(file);
        switch (c)
        {
          case '0':
            if (base == 0)
            {
              base = 8;
              flags |= SCAN_PREFIX_OK;
            }
            if ((flags & SCAN_NO_ZERO) != 0)
              flags &= ~(u32) (SCAN_SIGN_OK | SCAN_NO_ZERO | SCAN_NO_DIGITS);
            else
              flags &= ~(u32) (SCAN_SIGN_OK | SCAN_PREFIX_OK | SCAN_NO_DIGITS);
            goto int_ok;
          case '1': case '2': case '3': case '4': case '5': case '6': case '7':
            base = (u32) (s32) gt_scan_base_fix_00493144[base];
            flags &= ~(u32) (SCAN_SIGN_OK | SCAN_PREFIX_OK | SCAN_NO_DIGITS);
            goto int_ok;
          case '8': case '9':
            base = (u32) (s32) gt_scan_base_fix_00493144[base];
            if ((s32) base < 9)
              break;
            flags &= ~(u32) (SCAN_SIGN_OK | SCAN_PREFIX_OK | SCAN_NO_DIGITS);
            goto int_ok;
          case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
          case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
            if ((s32) base < 11)
              break;
            flags &= ~(u32) (SCAN_SIGN_OK | SCAN_PREFIX_OK | SCAN_NO_DIGITS);
            goto int_ok;
          case '+': case '-':
            if ((flags & SCAN_SIGN_OK) == 0)
              break;
            flags &= ~(u32) SCAN_SIGN_OK;
            goto int_ok;
          case 'X': case 'x':
            if ((flags & SCAN_PREFIX_OK) == 0 || p != buf + 1)
              break;
            base = 16;
            flags &= ~(u32) SCAN_PREFIX_OK;
            goto int_ok;
        }
        break;
      int_ok:
        *p++ = (s8) c;
        if (!scan_advance(file))
          break;
      }
      if ((flags & SCAN_NO_DIGITS) != 0)
      {
        /* only a sign: put it back */
        if (buf < p)
          gt_scan_unget_0037af8c((u32) (s32) p[-1], file);
        return assigned;
      }
      if (p[-1] == 'x' || p[-1] == 'X')
      {
        /* 0x without a digit behind it is the number 0 */
        p = p - 1;
        gt_scan_unget_0037af8c((u32) (s32) *p, file);
      }
      if ((flags & SCAN_SUPPRESS) == 0)
      {
        u32 number;
        *p = 0;
        number = is_unsigned ? gt_scan_strtoul_0037a314(reent, buf, 0, base) : gt_scan_strtol_00379d9c(reent, buf, 0, base);
        if ((flags & SCAN_POINTER) != 0)
          *(u32 *) scan_target(&args) = number;
        else if ((flags & SCAN_CHAR) != 0)
          *(u8 *) scan_target(&args) = (u8) number;
        else if ((flags & SCAN_SHORT) != 0)
          *(u16 *) scan_target(&args) = (u16) number;
        else if ((flags & (SCAN_LONG | SCAN_LONG_LONG)) == SCAN_LONG_LONG)
        {
          u64 wide = is_unsigned ? gt_scan_strtoull_0037a564(reent, buf, 0, base) : gt_scan_strtoll_0037a014(reent, buf, 0, base);
          u32 *target = scan_target(&args);
          target[0] = (u32) wide;
          target[1] = (u32) (wide >> 32);
        }
        else
          *(u32 *) scan_target(&args) = number;
        assigned = assigned + 1;
      }
      consumed = consumed + (s32) (p - buf);
    }
    else
    {
      s8 *p = buf;
      s8 *exp_start = 0;
      s32 zeros = 0;     /* leading zeros, dropped to save room in buf */
      s32 zeros_at_dot = 0;
      s32 exp_adjust = 0;
      if (width - 1 >= SCAN_BUF - 1)
        width = SCAN_BUF - 1;
      flags |= SCAN_SIGN_OK | SCAN_NO_DIGITS | SCAN_DOT_OK | SCAN_EXP_OK;
      for (; width != 0; width = width - 1)
      {
        u32 c = scan_peek(file);
        switch (c)
        {
          case '0':
            if ((flags & SCAN_NO_DIGITS) != 0)
            {
              flags &= ~(u32) SCAN_SIGN_OK;
              zeros = zeros + 1;
              goto float_skip;
            }
            /* fall through */
          case '1': case '2': case '3': case '4': case '5':
          case '6': case '7': case '8': case '9':
            flags &= ~(u32) (SCAN_SIGN_OK | SCAN_NO_DIGITS);
            goto float_ok;
          case '+': case '-':
            if ((flags & SCAN_SIGN_OK) == 0)
              break;
            flags &= ~(u32) SCAN_SIGN_OK;
            goto float_ok;
          case '.':
            if ((flags & SCAN_DOT_OK) == 0)
              break;
            flags &= ~(u32) (SCAN_SIGN_OK | SCAN_DOT_OK);
            zeros_at_dot = zeros;
            goto float_ok;
          case 'E': case 'e':
            if ((flags & SCAN_EXP_OK) == 0 || ((flags & SCAN_NO_DIGITS) != 0 && zeros == 0))
              break;
            if ((flags & SCAN_DOT_OK) == 0)
            {
              exp_adjust = zeros - zeros_at_dot;
              exp_start = p;
            }
            flags = (flags & ~(u32) (SCAN_EXP_OK | SCAN_DOT_OK)) | SCAN_SIGN_OK | SCAN_NO_DIGITS;
            zeros = 0;
            goto float_ok;
        }
        break;
      float_ok:
        *p++ = (s8) c;
      float_skip:
        consumed = consumed + 1;
        if (!scan_advance(file))
          break;
      }
      if (zeros != 0)
        flags &= ~(u32) SCAN_NO_DIGITS;
      if ((flags & SCAN_NO_DIGITS) != 0)
      {
        s32 c;
        if ((flags & SCAN_EXP_OK) != 0)
        {
          /* no number at all */
          while (buf < p)
            gt_scan_unget_0037af8c((u32) (s32) *--p, file);
          return assigned;
        }
        /* an e without digits belongs to what follows */
        c = *--p;
        consumed = consumed - 1;
        if (c != 'e' && c != 'E')
        {
          gt_scan_unget_0037af8c((u32) c, file);
          c = *--p;
          consumed = consumed - 1;
        }
        gt_scan_unget_0037af8c((u32) c, file);
        /* the exponent is read at exp_start + 1 below: the original finds stale stack bytes there */
        p[1] = 0;
      }
      if ((flags & SCAN_SUPPRESS) == 0)
      {
        s32 exponent = 0;
        u64 number;
        *p = 0;
        if ((flags & (SCAN_DOT_OK | SCAN_EXP_OK)) == SCAN_EXP_OK)
        {
          exp_adjust = zeros - zeros_at_dot;
          exp_start = p;
          exponent = -exp_adjust;
        }
        else if (exp_adjust != 0)
          exponent = (s32) gt_scan_strtol_00379d9c(reent, exp_start + 1, 0, 10) - exp_adjust;
        if (exp_adjust != 0)
        {
          /* zeros dropped behind the dot go into the exponent. The game's own printf reads %ld as 64 bits,
             the original passes 32 and so reads 0.05 as infinity; both words make it right. */
          if (!(exp_start < buf + SCAN_BUF - 11))
            exp_start = buf + SCAN_BUF - 12;
          gt_scan_sprintf_00333640(gt_u32_from_ptr(exp_start), gt_u32_from_ptr(gt_scan_exp_format_004b2048), (u32) exponent, (u32) (exponent >> 31));
        }
        number = gt_scan_strtod_00378abc(reent, buf, 0);
        if ((flags & (SCAN_LONG | SCAN_LONG_LONG)) != 0)
        {
          u32 *target = scan_target(&args);
          target[0] = (u32) number;
          target[1] = (u32) (number >> 32);
        }
        else
          *(float *) scan_target(&args) = gt_scan_narrow_0036dec8((u32) number, (u32) (number >> 32));
        assigned = assigned + 1;
      }
    }
  }

input_failure:
  return assigned != 0 ? assigned : -1;
}
