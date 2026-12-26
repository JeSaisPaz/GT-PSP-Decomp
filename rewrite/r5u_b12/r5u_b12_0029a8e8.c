/* GT PSP EBOOT 0x0029a8e8 - printf-style format engine over an output object. */
#include "r5u_b12.h"

static __inline__ u64 r5u_b12_bits64_u64(const R5uB12Bits64_0029a8e8 *bits)
{
  return ((u64)bits->hi << 32) | (u64)bits->lo;
}

static __inline__ void r5u_b12_bits64_set(R5uB12Bits64_0029a8e8 *bits, u64 value)
{
  bits->lo = (u32)value;
  bits->hi = (u32)(value >> 32);
}

s32 r5u_b12_0029a8e8(R5uB12Printf_0029a8e8 *out, u8 *text)
{
  R5uB12Bits64_0029a8e8 bits;
  R5uB12Bits64_0029a8e8 mant;
  R5uB12Bits64_0029a8e8 entry;
  u8 alloc_tmp[16];
  u8 sign_prefix[3];
  u8 exp_buf[5];
  u8 single_char;
  u8 sign_byte;
  char number_buf[700];
  char float_digits[700];
  char *digits_base;
  char *digits_ptr;
  char *dot_ptr;
  char *text_ptr;
  const char *digit_chars;
  u8 *percent;
  u8 *cursor GT_SLOT_INIT;
  u8 *token_ptr;
  u8 *segment_start;
  u8 *formatted GT_SLOT_INIT;
  u8 *method_text GT_SLOT_INIT;
  u8 *prefix_pos;
  u8 *exp_pos;
  u64 wide_value;
  u64 value_bits;
  u64 double_bits;
  u64 work_value;
  u32 flags;
  u32 prefix_bits;
  u32 prefix_len;
  u32 work_u32;
  u32 shift_amt;
  u32 digit_mask;
  u32 old_lo;
  u32 old_hi;
  u32 half_lo;
  u32 shifted_lo;
  u32 prev_lo;
  u32 exp_bits;
  u32 entry_mant_hi;
  s32 spec_char;
  s32 flag_ch;
  s32 width_value;
  s32 precision_value;
  s32 length_mod;
  s32 float_mode;
  s32 sign_char;
  s32 float_sign;
  s32 decimal_mode;
  s32 frac_flag;
  s32 digit_count;
  s32 content_len;
  s32 precision_zeros;
  s32 prefix_total;
  s32 trailing_spaces;
  s32 remaining_width;
  s32 chunk;
  s32 write_result;
  s32 temp_result;
  s32 local_exp;
  s32 table_low;
  s32 table_high;
  s32 table_mid;
  s32 table_index;
  s32 table_pos;
  s32 entry_exp;
  s32 diff;
  s32 digit_nonzero;
  s32 digit_value;
  s32 digit_pos;
  s32 decimal_point_pos;
  s32 last_sig;
  s32 iter;
  s32 loop_count;
  s32 produced;
  s32 scale_value;
  s32 hundreds;
  s32 tens;
  s32 total_len;
  s32 exponent_chars;
  s32 trailing_zeros;
  s32 sign_present;
  s32 leading_zero_pad;

  formatted = r5u_b12_data_00570fdc;
  method_text = 0;
  digits_base = number_buf + 650;
  GT_STORE_P(out->f_8_cursor , text);
  GT_STORE_P(out->f_4_start , text);
  out->f_1c_count = 0;

next_field:
  percent = r5u_b12_callee_00331ed0(GT_LOAD_P(u8, out->f_8_cursor), 0x25);
  if (percent != GT_LOAD_P(u8, out->f_4_start))
  {
    segment_start = GT_LOAD_P(u8, out->f_4_start);
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, segment_start, (s32)(percent - segment_start));
    if (write_result == -1)
    {
      return -1;
    }
    out->f_1c_count = write_result + out->f_1c_count;
  }
  cursor = percent + 1;
  if (*percent != '%')
  {
    return out->f_1c_count;
  }
  if (percent[1] == '%')
  {
    GT_STORE_P(out->f_4_start , cursor);
    GT_STORE_P(out->f_8_cursor , percent + 2);
    goto next_field;
  }
  GT_STORE_P(out->f_8_cursor , cursor);
  flags = 0;
  cursor = percent + 1;
  for (;;)
  {
    flag_ch = (s32)(s8)*cursor;
    if (flag_ch == 0x20)
    {
      flags = flags | 8;
    }
    else if (flag_ch == 0x23)
    {
      flags = flags | 0x10;
    }
    else if (flag_ch == 0x2b)
    {
      flags = flags | 2;
    }
    else if (flag_ch == 0x2d)
    {
      flags = flags | 1;
    }
    else if (flag_ch == 0x30)
    {
      flags = flags | 4;
    }
    else
    {
      break;
    }
    cursor = cursor + 1;
  }
  spec_char = (s32)(s8)*cursor;
  out->f_c_flags = flags;
  if ((u32)(spec_char - 0x30) < 10)
  {
    width_value = r5u_b12_callee_0029a880((GT_PTR32(u8) *) &cursor);
    spec_char = (s32)(s8)*cursor;
    token_ptr = cursor;
  }
  else
  {
    width_value = 0;
    token_ptr = cursor;
    if (spec_char == 0x2a)
    {
      width_value = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_8, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_8)(out);
      if (width_value < 0)
      {
        width_value = -width_value;
        flags = flags | 2;
      }
      token_ptr = cursor + 1;
      spec_char = (s32)(s8)cursor[1];
    }
  }
  out->f_10_width = width_value;
  precision_value = -1;
  cursor = token_ptr;
  if (spec_char == 0x2e)
  {
    cursor = token_ptr + 1;
    if ((u32)((s8)token_ptr[1] - 0x30) < 10)
    {
      precision_value = r5u_b12_callee_0029a880((GT_PTR32(u8) *) &cursor);
      if (precision_value < 0)
      {
        precision_value = 0;
      }
    }
    else
    {
      if (token_ptr[1] == 0x2a)
      {
        cursor = token_ptr + 2;
        precision_value = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_8, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_8)(out);
        if (precision_value < 0)
        {
          precision_value = 0;
        }
      }
      else
      {
        precision_value = 0;
      }
    }
    spec_char = (s32)(s8)*cursor;
  }
  out->f_14_precision = precision_value;
  if (spec_char == 0x4c)
  {
    length_mod = 3;
    spec_char = (s32)(s8)cursor[1];
    token_ptr = cursor + 1;
  }
  else if (spec_char == 0x68)
  {
    length_mod = 1;
    spec_char = (s32)(s8)cursor[1];
    token_ptr = cursor + 1;
  }
  else
  {
    length_mod = 0;
    token_ptr = cursor;
    if (spec_char == 0x6c)
    {
      token_ptr = cursor + 1;
      spec_char = (s32)(s8)cursor[1];
      length_mod = 2;
      if (spec_char == 0x6c)
      {
        token_ptr = cursor + 2;
        length_mod = 3;
        spec_char = (s32)(s8)cursor[2];
      }
    }
  }
  GT_STORE_P(out->f_4_start , token_ptr + 1);
  out->f_18_length = length_mod;
  formatted = r5u_b12_data_00570fdc;
  float_mode = 0;
  sign_char = 0;
  prefix_bits = 0;
  frac_flag = 0;
  decimal_mode = 0;

  switch (spec_char)
  {
  case 0x45:
  case 0x65:
    float_mode = spec_char;
    if (precision_value < 0)
    {
      precision_value = 6;
    }
    goto float_body;
  case 0x47:
  case 0x67:
    flags = flags | 0x40;
    float_mode = -1;
    if (precision_value < 1)
    {
      precision_value = 6;
    }
    goto float_body;
  case 0x66:
    float_mode = 0;
    if (precision_value < 0)
    {
      precision_value = 6;
    }
    goto float_body;
  case 0x58:
  case 0x78:
    if ((flags & 0x10) == 0)
    {
      sign_char = 0;
      frac_flag = 0;
      decimal_mode = 2;
      prefix_bits = 0;
    }
    else
    {
      prefix_bits = ((u32)spec_char << 0x10) | 0x3002;
      sign_char = 0;
      frac_flag = 0;
      decimal_mode = 2;
    }
    goto value_extract;
  case 0x70:
    spec_char = 0x78;
    length_mod = 0;
    flags = flags | 0x10;
    if ((flags & 0x10) == 0)
    {
      sign_char = 0;
      frac_flag = 0;
      decimal_mode = 2;
      prefix_bits = 0;
    }
    else
    {
      prefix_bits = ((u32)spec_char << 0x10) | 0x3002;
      sign_char = 0;
      frac_flag = 0;
      decimal_mode = 2;
    }
    goto value_extract;
  case 0x63:
    single_char = (u8)GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_8, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_8)(out);
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, &single_char, 1);
    if (write_result == -1)
    {
      goto error_exit;
    }
    out->f_1c_count = write_result + out->f_1c_count;
    goto cleanup_next;
  case 0x64:
  case 0x69:
    sign_char = -1;
    prefix_bits = 0;
    frac_flag = 0;
    decimal_mode = 1;
    goto value_extract;
  case 0x6f:
    spec_char = 0x6f;
    sign_char = 0;
    frac_flag = 0;
    decimal_mode = 0;
    if ((flags & 0x10) == 0)
    {
      prefix_bits = 0;
    }
    else
    {
      prefix_bits = 0x3001;
    }
    goto value_extract;
  case 0x73:
    GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_18, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_18)(&method_text, out);
    r5u_b12_callee_003815e0(&formatted, &method_text);
    r5u_b12_release_string(method_text, alloc_tmp);
    temp_result = (s32)r5u_b12_string_rep(formatted)->length;
    content_len = temp_result;
    if (precision_value >= 0 && temp_result > precision_value)
    {
      content_len = precision_value;
    }
    sign_char = 0;
    prefix_bits = 0;
    prefix_len = 0;
    prefix_total = 0;
    precision_zeros = 0;
    goto general_tail;
  case 0x74:
    spec_char = 0x74;
    sign_char = -1;
    prefix_bits = 0;
    decimal_mode = 1;
    if (precision_value < 1)
    {
      frac_flag = 0;
    }
    else
    {
      frac_flag = 1;
    }
    goto value_extract;
  case 0x75:
    spec_char = 0x75;
    sign_char = 0;
    frac_flag = 0;
    decimal_mode = 1;
    prefix_bits = 0;
    goto value_extract;
  default:
    temp_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_1c, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_1c)(out, spec_char);
    if (temp_result != -1)
    {
      goto cleanup_next;
    }
    goto error_exit;
  }

value_extract:
  if (length_mod == 0)
  {
    work_u32 = (u32)GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_8, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_8)(out);
    wide_value = (u64)(s64)(s32)work_u32;
    value_bits = (u64)work_u32;
  }
  else if ((u32)(length_mod - 2) < 2)
  {
    wide_value = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_c, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_c)(out);
    value_bits = wide_value;
  }
  else if (length_mod == 1)
  {
    work_u32 = (u32)GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_8, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_8)(out);
    wide_value = (u64)(s64)(s32)work_u32;
    value_bits = (u64)(work_u32 & 0xffff);
  }
  else
  {
    wide_value = 0;
    value_bits = 0;
  }
  if (sign_char < 0)
  {
    sign_char = 0x20;
    if ((flags & 8) == 0)
    {
      sign_char = 0;
    }
    if ((flags & 2) != 0)
    {
      sign_char = 0x2b;
    }
    if ((s64)wide_value < 0)
    {
      value_bits = (u64)(-(s64)wide_value);
      sign_char = 0x2d;
    }
  }
  bits.lo = (u32)value_bits;
  bits.hi = (u32)(value_bits >> 32);
  if (decimal_mode == 1)
  {
    dot_ptr = 0;
    temp_result = r5u_b12_callee_00325070(bits.lo, bits.hi);
    bits.lo = (u32)value_bits;
    bits.hi = (u32)(value_bits >> 32);
    digit_count = temp_result + 1;
    if (frac_flag != 0)
    {
      dot_ptr = digits_base - precision_value;
      if (digit_count <= precision_value)
      {
        digit_count = precision_value + 1;
      }
      digit_count = digit_count + 1;
      precision_value = -1;
    }
    digits_ptr = digits_base + (1 - digit_count);
    loop_count = digit_count - frac_flag;
    if (loop_count >= 1)
    {
      produced = 0;
      do
      {
        table_pos = loop_count - 1 - produced;
        digit_value = r5u_b12_callee_0042c29c(&bits, 0, r5u_b12_data_0048f940[table_pos].lo, r5u_b12_data_0048f940[table_pos].hi);
        if (dot_ptr == digits_ptr)
        {
          *digits_ptr = '.';
          digits_ptr = digits_ptr + 1;
        }
        produced = produced + 1;
        *digits_ptr = (char)(digit_value + '0');
        digits_ptr = digits_ptr + 1;
      } while (loop_count != produced);
    }
    text_ptr = digits_base + (1 - digit_count);
  }
  else
  {
    if (decimal_mode == 2)
    {
      if (spec_char == 0x58)
      {
        digit_chars = r5u_b12_data_0048baa0;
        shift_amt = 4;
        digit_mask = 0xf;
      }
      else
      {
        digit_chars = r5u_b12_data_0048ba90;
        shift_amt = 4;
        digit_mask = 0xf;
      }
    }
    else
    {
      digit_chars = r5u_b12_data_0048ba90;
      shift_amt = 3;
      digit_mask = 7;
    }
    work_value = value_bits;
    digits_ptr = digits_base;
    do
    {
      *digits_ptr = digit_chars[digit_mask & (u32)work_value];
      digits_ptr = digits_ptr - 1;
      work_value = work_value >> shift_amt;
    } while (work_value != 0);
    digit_count = (s32)(digits_base - digits_ptr);
    text_ptr = digits_base + (1 - digit_count);
  }
  /* The EBOOT takes strlen(text_ptr) here, but never writes the byte behind the digits: the copy's length depends on
     stale stack. Only digit_count characters are ever written out, so that is all the original guarantees. */
  r5u_b12_callee_003864c0(&formatted, text_ptr, (u32)digit_count);
  prefix_len = prefix_bits & 0xff;
  prefix_total = (sign_char != 0) + (s32)prefix_len;
  precision_zeros = 0;
  if (digit_count < precision_value)
  {
    precision_zeros = precision_value - digit_count;
  }
  content_len = digit_count;

general_tail:
  total_len = content_len + precision_zeros + prefix_total;
  trailing_spaces = 0;
  if (total_len < width_value)
  {
    remaining_width = width_value - total_len;
    if ((flags & 4) == 0)
    {
      trailing_spaces = remaining_width;
      if ((flags & 1) == 0)
      {
        if (remaining_width != 0)
        {
          while (remaining_width != 0)
          {
            chunk = (remaining_width < 0x11) ? remaining_width : 0x10;
            write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, r5u_b12_data_0048ba80, chunk);
            if (write_result == -1)
            {
              goto error_exit;
            }
            remaining_width = remaining_width - chunk;
            out->f_1c_count = write_result + out->f_1c_count;
          }
          trailing_spaces = 0;
        }
      }
    }
    else
    {
      precision_zeros = precision_zeros + remaining_width;
    }
  }
  prefix_pos = sign_prefix;
  if (sign_char != 0)
  {
    *prefix_pos = (u8)sign_char;
    prefix_pos = prefix_pos + 1;
  }
  if (prefix_len != 0)
  {
    *prefix_pos = (u8)(prefix_bits >> 8);
    prefix_pos = prefix_pos + 1;
    if (prefix_len != 1)
    {
      *prefix_pos = (u8)(prefix_bits >> 0x10);
      prefix_pos = prefix_pos + 1;
    }
  }
  write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, sign_prefix, (s32)(prefix_pos - sign_prefix));
  if (write_result == -1)
  {
    goto error_exit;
  }
  out->f_1c_count = write_result + out->f_1c_count;
  while (precision_zeros != 0)
  {
    chunk = (precision_zeros < 0x11) ? precision_zeros : 0x10;
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, r5u_b12_data_0048ba70, chunk);
    if (write_result == -1)
    {
      goto error_exit;
    }
    precision_zeros = precision_zeros - chunk;
    out->f_1c_count = write_result + out->f_1c_count;
  }
  if (content_len != 0)
  {
    if (r5u_b12_string_rep(formatted)->refs > -1)
    {
      r5u_b12_callee_00384ff8(&formatted);
    }
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, formatted, content_len);
    if (write_result == -1)
    {
      goto error_exit;
    }
    out->f_1c_count = write_result + out->f_1c_count;
  }
  if (trailing_spaces != 0)
  {
    do
    {
      chunk = (trailing_spaces < 0x11) ? trailing_spaces : 0x10;
      write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, r5u_b12_data_0048ba80, chunk);
      if (write_result == -1)
      {
        goto error_exit;
      }
      trailing_spaces = trailing_spaces - chunk;
      out->f_1c_count = write_result + out->f_1c_count;
    } while (trailing_spaces != 0);
  }
  goto cleanup_next;

float_body:
  float_sign = 0x20;
  if ((flags & 8) == 0)
  {
    float_sign = 0;
  }
  if ((flags & 2) != 0)
  {
    float_sign = 0x2b;
  }
  double_bits = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_14, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_14)(out);
  if ((s64)double_bits < 0)
  {
    double_bits = double_bits & 0x7fffffffffffffffULL;
    float_sign = 0x2d;
  }
  r5u_b12_bits64_set(&bits, double_bits);
  local_exp = 0;
  if (bits.lo != 0 || bits.hi != 0)
  {
    table_low = 0;
    table_high = 0x279;
    for (;;)
    {
      table_mid = (table_low + table_high) >> 1;
      if (r5u_b12_data_0048fd10[table_mid].lo == bits.lo)
      {
        local_exp = table_mid;
        if (r5u_b12_data_0048fd10[table_mid].hi == bits.hi)
        {
          break;
        }
      }
      local_exp = table_low;
      if (table_low == table_mid)
      {
        break;
      }
      if (bits.hi < r5u_b12_data_0048fd10[table_mid].hi)
      {
        table_high = table_mid;
      }
      else if (bits.hi == r5u_b12_data_0048fd10[table_mid].hi)
      {
        if (bits.lo < r5u_b12_data_0048fd10[table_mid].lo)
        {
          table_high = table_mid;
        }
        else
        {
          table_low = table_mid;
        }
      }
      else
      {
        table_low = table_mid;
      }
    }
    local_exp = local_exp - 0x144;
  }
  if (float_mode < 0)
  {
    if (local_exp < -4)
    {
      float_mode = spec_char - 2;
    }
    else
    {
      float_mode = 0;
      if (precision_value <= local_exp)
      {
        float_mode = spec_char - 2;
      }
    }
  }
  digit_count = precision_value + 1;
  table_index = local_exp + 0x144;
  decimal_point_pos = 1;
  if (float_mode == 0)
  {
    decimal_point_pos = local_exp + 1;
    if (local_exp < 0)
    {
      local_exp = 0;
      decimal_point_pos = 1;
      table_index = 0x144;
    }
    digit_count = digit_count + local_exp;
  }
  exp_bits = (bits.hi >> 0x14) & 0x7ff;
  mant.hi = bits.hi & 0xfffff;
  if (exp_bits != 0)
  {
    mant.hi = mant.hi | 0x100000;
  }
  mant.lo = bits.lo;
  if (table_index < digit_count)
  {
    digit_count = table_index;
  }
  last_sig = 0;
  if (digit_count > 0)
  {
    table_pos = table_index;
    digit_pos = 0;
    iter = 0;
    do
    {
      entry.lo = r5u_b12_data_0048fd10[table_pos].lo;
      entry.hi = r5u_b12_data_0048fd10[table_pos].hi;
      entry_exp = (s32)((entry.hi >> 0x14) & 0x7ff);
      entry_mant_hi = entry.hi & 0xfffff;
      if (entry_exp != 0)
      {
        entry_mant_hi = entry_mant_hi | 0x100000;
      }
      diff = (s32)(exp_bits - (u32)entry_exp);
      digit_nonzero = 0;
      digit_value = 0;
      if (diff >= 0)
      {
        old_lo = mant.lo;
        old_hi = mant.hi;
        half_lo = old_lo >> 1;
        shifted_lo = old_lo << ((u32)diff & 0x1f);
        exp_bits = exp_bits - (u32)diff;
        mant.lo = shifted_lo;
        mant.hi = (half_lo >> ((~(u32)diff) & 0x1f)) | (old_hi << ((u32)diff & 0x1f));
        if (((u32)diff & 0x20) != 0)
        {
          mant.lo = 0;
          mant.hi = shifted_lo;
        }
        digit_nonzero = r5u_b12_callee_0042c29c(&mant, (u32)diff & 0x20, entry.lo, entry_mant_hi);
        digit_value = digit_nonzero;
        if ((mant.lo != 0 || mant.hi != 0) && mant.hi < 0x100000)
        {
          prev_lo = mant.lo;
          do
          {
            mant.lo = prev_lo << 1;
            mant.hi = (prev_lo >> 0x1f) | (mant.hi << 1);
            exp_bits = exp_bits - 1;
            prev_lo = mant.lo;
          } while (mant.hi < 0x100000);
        }
      }
      if (digit_pos == decimal_point_pos)
      {
        float_digits[decimal_point_pos] = '.';
        digit_pos = decimal_point_pos + 1;
        last_sig = decimal_point_pos;
      }
      float_digits[digit_pos] = (char)(digit_value + '0');
      digit_pos = digit_pos + 1;
      iter = iter + 1;
      table_pos = table_pos - 1;
      if (digit_nonzero != 0)
      {
        last_sig = digit_pos;
      }
    } while (digit_count != iter);
  }
  sign_present = (float_sign != 0);
  if (float_mode == 0)
  {
    if (precision_value != 0 || (flags & 0x10) != 0)
    {
      if (decimal_point_pos == last_sig)
      {
        last_sig = last_sig + 1;
      }
    }
    trailing_zeros = (precision_value + local_exp + 2) - last_sig;
    exponent_chars = 0;
  }
  else
  {
    trailing_zeros = (precision_value + 2) - last_sig;
    if ((flags & 0x40) != 0)
    {
      trailing_zeros = 0;
      if ((flags & 0x10) != 0 && last_sig == 1)
      {
        last_sig = 2;
      }
    }
    exponent_chars = 5;
    if ((u32)(local_exp + 99) < 199)
    {
      exponent_chars = 4;
    }
  }
  total_len = exponent_chars + trailing_zeros + (s32)sign_present + last_sig;
  leading_zero_pad = 0;
  trailing_spaces = 0;
  if (total_len < width_value)
  {
    remaining_width = width_value - total_len;
    leading_zero_pad = remaining_width;
    if ((flags & 4) == 0)
    {
      leading_zero_pad = 0;
      trailing_spaces = remaining_width;
      if ((flags & 1) == 0)
      {
        while (remaining_width != 0)
        {
          chunk = (remaining_width < 0x11) ? remaining_width : 0x10;
          write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, r5u_b12_data_0048ba80, chunk);
          if (write_result == -1)
          {
            goto error_exit;
          }
          remaining_width = remaining_width - chunk;
          out->f_1c_count = write_result + out->f_1c_count;
        }
        leading_zero_pad = 0;
        trailing_spaces = 0;
      }
    }
  }
  if (sign_present != 0)
  {
    sign_byte = (u8)float_sign;
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, &sign_byte, 1);
    if (write_result == -1)
    {
      goto error_exit;
    }
    out->f_1c_count = write_result + out->f_1c_count;
  }
  while (leading_zero_pad != 0)
  {
    chunk = (leading_zero_pad < 0x11) ? leading_zero_pad : 0x10;
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, r5u_b12_data_0048ba70, chunk);
    if (write_result == -1)
    {
      goto error_exit;
    }
    leading_zero_pad = leading_zero_pad - chunk;
    out->f_1c_count = write_result + out->f_1c_count;
  }
  if (last_sig != 0)
  {
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, float_digits, last_sig);
    if (write_result == -1)
    {
      goto error_exit;
    }
    out->f_1c_count = write_result + out->f_1c_count;
  }
  while (trailing_zeros != 0)
  {
    chunk = (trailing_zeros < 0x11) ? trailing_zeros : 0x10;
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, r5u_b12_data_0048ba70, chunk);
    if (write_result == -1)
    {
      goto error_exit;
    }
    trailing_zeros = trailing_zeros - chunk;
    out->f_1c_count = write_result + out->f_1c_count;
  }
  if (float_mode != 0)
  {
    exp_buf[0] = (u8)float_mode;
    exp_buf[1] = '+';
    scale_value = local_exp;
    if (local_exp < 0)
    {
      scale_value = -local_exp;
      exp_buf[1] = '-';
    }
    hundreds = r5u_b12_callee_0042c3c4(&scale_value, 100);
    exp_pos = &exp_buf[2];
    if (hundreds != 0)
    {
      exp_buf[2] = (u8)(hundreds + '0');
      exp_pos = &exp_buf[3];
    }
    tens = r5u_b12_callee_0042c3c4(&scale_value, 10);
    *exp_pos = (u8)(tens + '0');
    exp_pos[1] = (u8)(scale_value + '0');
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, exp_buf, (s32)(exp_pos + 2 - exp_buf));
    if (write_result == -1)
    {
      goto error_exit;
    }
    out->f_1c_count = write_result + out->f_1c_count;
  }
  while (trailing_spaces != 0)
  {
    chunk = (trailing_spaces < 0x11) ? trailing_spaces : 0x10;
    write_result = GT_LOAD_FN(GtFn_R5uB12PrintfVt_0029a8e8_f_24, GT_LOAD_P(R5uB12PrintfVt_0029a8e8, out->f_0)->f_24)(out, r5u_b12_data_0048ba80, chunk);
    if (write_result == -1)
    {
      goto error_exit;
    }
    trailing_spaces = trailing_spaces - chunk;
    out->f_1c_count = write_result + out->f_1c_count;
  }
  goto cleanup_next;

cleanup_next:
  r5u_b12_release_string(formatted, alloc_tmp);
  goto next_field;

error_exit:
  r5u_b12_release_string(formatted, alloc_tmp);
  return -1;
}
