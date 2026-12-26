/* GT PSP EBOOT core call-chain wrappers (amt911 src/core/chains.cpp): call a helper with the same
 * arguments and return this, or pack and store a state word. */
#ifndef C2_CHAINS_H
#define C2_CHAINS_H
#include "../include/gt_types.h"

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

typedef struct C2Holder { GT_PTR32(void) value_00; } C2Holder;
typedef struct C2Facade { u8 reserved_00[4]; GT_PTR32(void) target_04; } C2Facade;
typedef struct C2FloatPair { float value_00; float value_04; } C2FloatPair;
typedef struct C2ColorState {
    float value_00;
    float value_04;
    float value_08;
    float value_0c;
    u32 mask_10;
} C2ColorState;
_Static_assert(offsetof(C2FloatPair, value_04) == 4, "C2FloatPair value_04");
_Static_assert(sizeof(C2FloatPair) == 8, "C2FloatPair size");
_Static_assert(offsetof(C2ColorState, mask_10) == 0x10, "C2ColorState mask_10");
_Static_assert(sizeof(C2ColorState) == 0x14, "C2ColorState size");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(C2Facade, target_04) == 4, "C2Facade target_04");
_Static_assert(sizeof(C2Facade) == 8, "C2Facade size");
#endif

extern void c2_holder_init_00272aa0(C2Holder *self);
extern void c2_holder_append_00385054(C2Holder *self, const C2Holder *source);
extern void c2_holder_assign_float_0029ec90(C2Holder *self, float value);
extern void c2_holder_assign_word_0029e0f4(C2Holder *self, u32 value);
extern void c2_holder_assign_word_0029ec10(C2Holder *self, u32 value);
extern void c2_holder_assign_default_0029ecd0(C2Holder *self, u32, u32, u32);
extern void c2_holder_copy_00272abc(C2Holder *out, const C2Holder *source);
extern void c2_holder_convert_0020bd80(C2Holder *self, const C2Holder *source);
extern void c2_holder_assign_pair_0029ec50(C2Holder *self, u32 unused_argument, u32 first_word, u32 second_word);
extern void c2_holder_assign_pair_0029dfe8(C2Holder *self, u32 unused_argument, u32 first_word, u32 second_word);
extern void c2_float_pair_from_001721dc(C2FloatPair *out, const C2Holder *source);
extern void c2_color_state_from_001ffed8(C2ColorState *out, const C2Holder *source);
extern void c2_facade_write_u64_002a4fd0(C2Facade *self, u32, u32, u32);
extern void c2_facade_write_u64_002a5100(C2Facade *self, u32, u32, u32);
extern void c2_facade_write_u64_002a51a0(C2Facade *self, u32, u32, u32);
extern void c2_facade_write_float_002a5070(C2Facade *self, float value);
extern void c2_facade_read_u32be_002a5288(C2Facade *self, u32 *out);
extern void c2_facade_read_u16be_002a5318(C2Facade *self, u16 *out);
extern void c2_facade_read_u16be_002a53a8(C2Facade *self, u16 *out);
extern void c2_facade_read_u8_002a5438(C2Facade *self, u8 *out);
extern void c2_facade_read_u8_002a54c8(C2Facade *self, u8 *out);
extern void c2_facade_read_bool_002a5558(C2Facade *self, u8 *out);
extern void c2_facade_read_string_002a59dc(C2Facade *self, C2Holder *out);
extern void c2_facade_apply_element_002a6cf4(C2Facade *self, const C2Holder *element);
extern u32 c2_pack_state_word_00351630(u32 field0, u32 field1, u32 field2, u32 field3, u32 field4, u32 field5);
extern void c2_store_state_word_00351678(u32 state);

C2Holder *c2_chain_call_return_self_00272b88(C2Holder *self);
C2Holder *c2_chain_call_return_self_00272bc8(C2Holder *self);
C2Holder *c2_chain_call_return_self_00272bf8(C2Holder *self);
C2Holder *c2_chain_call_return_self_00272c30(C2Holder *self);
C2Holder *c2_chain_call_return_self_00272c60(C2Holder *self);
C2Holder *c2_chain_call_return_self_00272d70(C2Holder *self);
C2Holder *c2_chain_call_return_self_002a7710(C2Holder *self, const C2Holder *source);
C2Holder *c2_chain_call_return_self_003885ac(C2Holder *self, float value);
C2Holder *c2_chain_call_return_self_003e5040(C2Holder *self, u32 value);
C2FloatPair *c2_chain_call_return_self_003e5098(C2FloatPair *out, const C2Holder *source);
C2ColorState *c2_chain_call_return_self_003ebe08(C2ColorState *out, const C2Holder *source);
C2Holder *c2_chain_call_return_self_003efbd0(C2Holder *self, u32 value);
C2Holder *c2_chain_call_return_self_003f3be0(C2Holder *out, const C2Holder *source);
C2Holder *c2_chain_call_return_self_003f3c08(C2Holder *self, const C2Holder *source);
C2Holder *c2_chain_call_return_self_0042d41c(C2Holder *self, u32 value2, u32 value3, u32 value4);
C2Holder *c2_chain_call_return_self_0042d44c(C2Holder *self, u32 unused_argument, u32 first_word, u32 second_word);
C2Holder *c2_chain_call_return_self_0042d50c(C2Holder *self, u32 unused_argument, u32 first_word, u32 second_word);
C2Facade *c2_chain_call_return_self_0042d7f4(C2Facade *self, u64 value);
C2Facade *c2_chain_call_return_self_0042d878(C2Facade *self, float value);
C2Facade *c2_chain_call_return_self_0042d8f8(C2Facade *self, u64 value);
C2Facade *c2_chain_call_return_self_0042d97c(C2Facade *self, u64 value);
C2Facade *c2_chain_call_return_self_0042da58(C2Facade *self, u32 *out);
C2Facade *c2_chain_call_return_self_0042dad8(C2Facade *self, u16 *out);
C2Facade *c2_chain_call_return_self_0042db5c(C2Facade *self, u16 *out);
C2Facade *c2_chain_call_return_self_0042dbe0(C2Facade *self, u8 *out);
C2Facade *c2_chain_call_return_self_0042dc64(C2Facade *self, u8 *out);
C2Facade *c2_chain_call_return_self_0042dce8(C2Facade *self, u8 *out);
C2Facade *c2_chain_call_return_self_0042eaac(C2Facade *self, C2Holder *out);
C2Facade *c2_chain_call_return_self_00430248(C2Facade *self, const C2Holder *element);
void c2_chain_call_then_003516a0(u32 field0, u32 field1, u32 field2, u32 field3, u32 field4, u32 field5);
#endif
