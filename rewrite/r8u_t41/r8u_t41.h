/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 8u hand-written basic_string helpers. */
#ifndef GT_R8U_T41_H
#define GT_R8U_T41_H
#include "../include/gt_types.h"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#define R8U_A(x) ((u32)(__UINTPTR_TYPE__)(x))

struct R8uT41String {
    GT_PTR32(u8) data;
};

/* Copy-on-write basic_string buffer: metadata sits before the character data. */
struct R8uT41Buffer {
    u32 length;
    u32 capacity;
    s32 refs;
    u8 chars[1];
};

extern u8 r8u_t41_str_004b18a0[];
extern u8 r8u_t41_str_004b18b8[];
extern u8 r8u_t41_str_004b191c[];
extern u8 r8u_t41_u8_004d7e28;

extern void r8u_t41_h_00356ddc(const u8 *what);
extern void r8u_t41_h_00332018(void *dst, u32 value, u32 count);
extern void r8u_t41_h_00375a88(void *dst, const void *src, u32 count);
extern void r8u_t41_h_00375bac(void *dst, const void *src, u32 count);
extern void r8u_t41_h_00470b68(struct R8uT41String *self, u32 pos, u32 removed, u32 added);
extern struct R8uT41String *r8u_t41_h_00470d38(struct R8uT41String *self, u32 pos, u32 old_length, u8 *source, u32 count);
extern void r8u_t41_h_00471840(struct R8uT41String *self, u32 wanted);

struct R8uT41String *fn_str_basic_string_assign_00470dd8(struct R8uT41String *self, u8 *source, u32 count);
struct R8uT41String *fn_str_basic_string_m_replace_aux_00470fac(struct R8uT41String *self, u32 pos, u32 removed, u32 added, s8 character);
struct R8uT41String *fn_str_basic_string_erase_0047198c(struct R8uT41String *self, u32 count, s8 character);
struct R8uT41String *fn_str_basic_string_append_00471af8(struct R8uT41String *self, u8 *source, u32 count);

#endif
