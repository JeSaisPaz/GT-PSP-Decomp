/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7 libc helpers. */
#ifndef GT_R7_LIBC_H
#define GT_R7_LIBC_H

#include "../include/gt_types.h"

static __inline__ __attribute__((unused)) u32 r7lc_to_bits(float value)
{
    u32 bits;
    __builtin_memcpy(&bits, &value, 4);
    return bits;
}

static __inline__ __attribute__((unused)) float r7lc_from_bits(u32 bits)
{
    float value;
    __builtin_memcpy(&value, &bits, 4);
    return value;
}

typedef struct R7FloatParts {
    u32 kind;
    u32 sign;
    s32 exponent;
    u32 mantissa;
} R7FloatParts;

typedef struct R7DoubleWords {
    u32 low;
    u32 high;
} R7DoubleWords;

typedef struct R7DoubleParts {
    u32 kind;
    u32 sign;
    s32 exponent;
    u32 reserved_c;
    u32 mantissa_lo;
    u32 mantissa_hi;
} R7DoubleParts;

typedef struct R7LibcWordPair {
    u32 first;
    u32 second;
} R7LibcWordPair;

_Static_assert(sizeof(R7FloatParts) == 16, "R7FloatParts size");
_Static_assert(offsetof(R7FloatParts, sign) == 4, "R7FloatParts.sign");
_Static_assert(offsetof(R7FloatParts, exponent) == 8, "R7FloatParts.exponent");
_Static_assert(offsetof(R7FloatParts, mantissa) == 12, "R7FloatParts.mantissa");
_Static_assert(sizeof(R7DoubleWords) == 8, "R7DoubleWords size");
_Static_assert(sizeof(R7DoubleParts) == 24, "R7DoubleParts size");
_Static_assert(offsetof(R7DoubleParts, sign) == 4, "R7DoubleParts.sign");
_Static_assert(offsetof(R7DoubleParts, exponent) == 8, "R7DoubleParts.exponent");
_Static_assert(offsetof(R7DoubleParts, reserved_c) == 12, "R7DoubleParts.reserved_c");
_Static_assert(offsetof(R7DoubleParts, mantissa_lo) == 16, "R7DoubleParts.mantissa_lo");
_Static_assert(offsetof(R7DoubleParts, mantissa_hi) == 20, "R7DoubleParts.mantissa_hi");
_Static_assert(sizeof(R7LibcWordPair) == 8, "R7LibcWordPair size");

float libc_float_abs_bits_003623a4(float value);
float libc_roundf_003624a0(float x);
float libc_truncf_00362684(float x);
float libc_sqrtf_soft_00368020(float x);
u32 libc_double_high_flag_0036a27c(u32 unused, u32 high);
u32 libc_double_magnitude_class_0036a4fc(u32 low, u32 high);
u32 libc_float_is_finite_0036ac94(float value);
u32 libc_float_is_nan_0036acb0(float value);
float libc_double_combine_sign_0036ae30(float magnitude, float sign);
u32 libc_compare_u64_0036ae4c(u32 low_a, s32 high_a, u32 low_b, s32 high_b);
void libc_unpack_float_0036df2c(const u32 *bits_ptr, R7FloatParts *parts);
void libc_unpack_double_0036e314(const R7DoubleWords *words, R7DoubleParts *parts);
s32 libc_compare_parts_0036e440(const R7DoubleParts *a, const R7DoubleParts *b);
float libc_pack_float_0036e564(const R7FloatParts *parts);
u8 *libc_read_varint_0036e7a4(u8 *cursor, u32 *out);
u8 *libc_read_svarint_0036e7d8(u8 *cursor, u32 *out);
u8 *libc_read_varint_00371d14(u8 *cursor, u32 *out);
u8 *libc_read_svarint_00371d48(u8 *cursor, u32 *out);
u32 libc_mark_state_003739d8(u32 unused, R7LibcWordPair *state);
u32 libc_fopen_mode_flags_003745bc(u32 *error, const s8 *mode, u32 *flags_out);
const u8 *libc_strchr_00377a50(const u8 *s, u32 c);
u8 *libc_strcpy_00377b6c(u8 *dst, const u8 *src);
s32 libc_strncmp_003786bc(const u8 *a, const u8 *b, u32 count);
u8 *libc_strncpy_00378830(u8 *dst, const u8 *src, u32 count);
const s8 *libc_sccl_0037b148(u8 *tab, const s8 *fmt);

#endif
