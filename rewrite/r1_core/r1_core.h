/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - Range 1 core readable rewrites.
 * Engine plumbing, script-bridge methods, collections and generic helpers.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md).
 */
#ifndef GT_R1_CORE_H
#define GT_R1_CORE_H

#include "r1_common.h"

u32 core_tail_12607c_33498(u32 a0, u32 a1);
u32 core_tail_12607c_334a0(u32 a0, u32 a1);
extern u32 fn_0012607c(u32 arg);


/* Object allocation/register helpers. */
extern void *core_alloc_00257c20(u32 size, u32 align);
extern void core_construct_00007c34(u8 *object);
extern void core_construct_000096ac(u8 *object);
extern void core_construct_00031550(u8 *object);
extern void core_construct_00031978(u8 *object);
extern void core_construct_00033468(u8 *object);
extern void core_construct_000484e4(u8 *object);
extern void core_construct_00040238(u8 *object);
extern void core_construct_000206c0(u8 *object);
extern void core_construct_00041394(u8 *object);
extern void core_construct_00042134(u8 *object);
extern void core_construct_00044b00(u8 *object);
extern void core_construct_00036244(u8 *object);
extern void core_construct_00006330(u8 *object);
extern void core_construct_0000741c(u8 *object);
extern void core_construct_00018be8(u8 *object);
extern void core_construct_00029838(u8 *object);
extern void core_construct_0004b37c(u8 *object);
extern void core_construct_0000bcd8(u8 *object);
extern void core_construct_0003f230(u8 *object);
extern u32 core_register_00165190(GtObjectPrefix *owner, GT_PTR32(u8) *slot);
extern u32 core_register_0020bd20(GtObjectPrefix *owner, GT_PTR32(u8) *slot);
extern u32 core_register_00272ab4(GtObjectPrefix *owner, GT_PTR32(u8) *slot);
extern u32 core_register_001fd3d0(GtObjectPrefix *owner, GT_PTR32(u8) *slot);
extern u32 core_register_00226218(GtObjectPrefix *owner, GT_PTR32(u8) *slot);

u32 core_alloc_register_00007cc8(GtObjectPrefix *owner);
u32 core_alloc_register_000098fc(GtObjectPrefix *owner);
u32 core_alloc_register_000316c0(GtObjectPrefix *owner);
u32 core_alloc_register_00031ce0(GtObjectPrefix *owner);
u32 core_alloc_register_00033930(GtObjectPrefix *owner);
u32 core_alloc_register_00048ab8(GtObjectPrefix *owner);
u32 core_alloc_register_00040378(GtObjectPrefix *owner);
u32 core_alloc_register_00020f70(GtObjectPrefix *owner);
u32 core_alloc_register_000414d4(GtObjectPrefix *owner);
u32 core_alloc_register_00042274(GtObjectPrefix *owner);
u32 core_alloc_register_00044c00(GtObjectPrefix *owner);
u32 core_alloc_register_00036384(GtObjectPrefix *owner);
u32 core_alloc_register_000064a4(GtObjectPrefix *owner);
u32 core_alloc_register_0000757c(GtObjectPrefix *owner);
void core_alloc_register_00018d34(GtObjectPrefix *owner);
u32 core_alloc_register_00029968(GtObjectPrefix *owner);
u32 core_alloc_register_0004b4bc(GtObjectPrefix *owner);
u32 core_alloc_register_0000be94(GtObjectPrefix *owner);
u32 core_alloc_register_0003f370(GtObjectPrefix *owner);


/* Wrapper helpers (batch 2). */
extern void core_first_001fd3d0(GtObjectPrefix *self, const u8 *tag, u32 a2, u32 a3);
extern u32 core_tailfn_00005d10(GtObjectPrefix *self, s32 *argument);
extern const u8 core_ref_004f2ed8[];
u32 core_dispatch_pair_00005e50(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern void core_first_00165190(GtObjectPrefix *self, const u8 *tag, u32 a2, u32 a3);
extern u32 core_tailfn_00006698(GtObjectPrefix *self, s32 *argument);
u32 core_dispatch_pair_00006744(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
u32 core_dispatch_pair_00006784(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern void core_first_00272ab4(GtObjectPrefix *self, const u8 *tag, u32 a2, u32 a3);
extern u32 core_tailfn_0003f4fc(GtObjectPrefix *self, s32 *argument);
u32 core_dispatch_pair_0003fa60(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_00041824(GtObjectPrefix *self, s32 *argument);
u32 core_dispatch_pair_000419cc(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_00042f5c(GtObjectPrefix *self, s32 *argument);
u32 core_dispatch_pair_00043048(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_000487bc(GtObjectPrefix *self, s32 *argument);
u32 core_dispatch_pair_000488a8(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_000495b4(GtObjectPrefix *self, s32 *argument);
u32 core_dispatch_pair_00049ba4(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_000097b0(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_pair_000098bc(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_00013f20(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_pair_000140bc(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_0003d808(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_pair_0003d8f4(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_0004073c(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_pair_000408e4(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_00020838(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_00020f30(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern void core_first_00226218(GtObjectPrefix *self, const u8 *tag, u32 a2, u32 a3);
extern u32 core_tailfn_000256fc(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_00026690(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_00031b2c(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_00031c18(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_00034f10(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_00034ffc(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern u32 core_tailfn_0000481c(GtObjectPrefix *self, s32 *argument);
u32 core_call_then_tail_with_argument_00004908(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3);
extern void core_ctor_00040478(u8 *object, u32 argument);
extern u32 core_insert_00272ab4(GtObjectPrefix *owner, void *slot);
u32 core_build_and_assign_00040590(GtObjectPrefix *owner, u32 argument);
extern void core_ctor_000415d4(u8 *object, u32 argument);
u32 core_build_and_assign_000416f4(GtObjectPrefix *owner, u32 argument);
extern void core_ctor_00042374(u8 *object, u32 argument);
u32 core_build_and_assign_0004248c(GtObjectPrefix *owner, u32 argument);
extern void core_ctor_00044d00(u8 *object, u32 argument);
u32 core_build_and_assign_00044e18(GtObjectPrefix *owner, u32 argument);
extern void core_ctor_0004b5bc(u8 *object, u32 argument);
u32 core_build_and_assign_0004b6d4(GtObjectPrefix *owner, u32 argument);
void core_holder_new_00044db8(GtObjectPrefix *out, u32 argument);
extern void core_base_0024f224(GtObjectPrefix *self, u32 *word);
extern u32 core_slot_004deb1c;
GtObjectPrefix *core_construct_from_word_0001e14c(GtObjectPrefix *self);
extern u32 core_slot_004deb18;
GtObjectPrefix *core_construct_from_word_0001e184(GtObjectPrefix *self);
extern const u8 core_vtable_004b8dc0[];
const u8 *core_store_vtable_return_00007ee8(GtObjectPrefix *self);

/* Reference-counted base helpers (thunks to the shared 0x00257a78 / 0x00257ab8 stores). */
extern void core_base_ctor_00272acc(GtObjectPrefix *object);
extern void core_ref_store_0027cfa4(GT_PTR32(GtObjectPrefix) *slot, GT_PTR32(GtObjectPrefix) *source);
extern void core_ref_store_002943e8(GT_PTR32(GtObjectPrefix) *slot, GT_PTR32(GtObjectPrefix) *source);
extern void core_ref_store_00272ac4(GT_PTR32(GtObjectPrefix) *slot, GT_PTR32(GtObjectPrefix) *source);
extern const u8 core_vtable_004b4bd8[];

/* 0x1c-byte list node built by 0x00004948 / 0x00004cc8. */
typedef struct GtRefNode {
    GtObjectPrefix header;  /* +0x00 */
    GT_PTR32(GtObjectPrefix) first;  /* +0x14 */
    GT_PTR32(GtObjectPrefix) second; /* +0x18 */
} GtRefNode;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(GtRefNode) == 0x1c, "GtRefNode size");
_Static_assert(offsetof(GtRefNode, first) == 0x14, "GtRefNode.first");
_Static_assert(offsetof(GtRefNode, second) == 0x18, "GtRefNode.second");
#endif

/* Event/listener node with vtable 0x004b9348, built by 0x000484e4..0x00048664. */
extern const u8 core_vtable_004b9348[];
typedef struct GtEventNode {
    GtObjectPrefix header;  /* +0x00 */
    u32 field_14;           /* +0x14 */
    u32 arg_a2;             /* +0x18 */
    u32 arg_a3;             /* +0x1c */
    u16 arg_t0;             /* +0x20 */
    u16 arg_t1;             /* +0x22 */
} GtEventNode;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(GtEventNode) == 0x24, "GtEventNode size");
_Static_assert(offsetof(GtEventNode, arg_a2) == 0x18, "GtEventNode.arg_a2");
_Static_assert(offsetof(GtEventNode, arg_a3) == 0x1c, "GtEventNode.arg_a3");
_Static_assert(offsetof(GtEventNode, arg_t0) == 0x20, "GtEventNode.arg_t0");
_Static_assert(offsetof(GtEventNode, arg_t1) == 0x22, "GtEventNode.arg_t1");
#endif

void core_event_init_000484e4(GtObjectPrefix *self);
void core_event_init_0004852c(GtObjectPrefix *self, u32 a1, u32 arg_a2, u32 arg_a3, u32 arg_t0_word);
void core_event_init_00048590(GtObjectPrefix *self, u32 a1, u32 arg_a2, u32 arg_a3, u32 arg_t0_word);
void core_event_init_000485f4(GtObjectPrefix *self, u32 a1, u32 arg_a2, u32 arg_a3, u32 arg_t0_word, u32 arg_t1_word);
void core_event_init_00048664(GtObjectPrefix *self, u32 a1, u32 arg_a2, u32 arg_a3, u32 arg_t0_word, u32 arg_t1_word);

void fn_str_mdomnodelist_callee(GtObjectPrefix *owner, GT_PTR32(GtObjectPrefix) *first,
                                GT_PTR32(GtObjectPrefix) *second);
u32 fn_00004cc8(GtObjectPrefix *owner, GT_PTR32(GtObjectPrefix) *first, GT_PTR32(GtObjectPrefix) *second);
void wrap_sysmemuserforus_caller_242c(GtObjectPrefix *owner, u32 argument);
void wrap_sysmemuserforus_caller_b674(GtObjectPrefix *owner, u32 argument);

/* 0xf0-byte core object with a primary vtable at +0 and a secondary one at +0x38. */
typedef struct GtCoreObjectF0 {
    GtObjectPrefix header;  /* +0x00 */
    u8 reserved_14[0x24];   /* +0x14 */
    GT_PTR32(const u8) second_vtbl;  /* +0x38 */
    u8 reserved_3c[0xac];   /* +0x3c */
    u32 field_e8;           /* +0xe8 */
    u32 field_ec;           /* +0xec */
} GtCoreObjectF0;

/* Object whose subobject at +0x18 is constructed by 0x0010ba6c. */
typedef struct GtCoreSlot18Object {
    GtObjectPrefix header;  /* +0x00 */
    u32 field_14;           /* +0x14 */
    u32 field_18;           /* +0x18 */
} GtCoreSlot18Object;

/* Two-word reference slot initialised by 0x00007ec4. */
typedef struct GtCoreSlotObject {
    GT_PTR32(const u8) vtbl;         /* +0x00 */
    u32 value;              /* +0x04 */
} GtCoreSlotObject;

/* Large core state object shared by the lock/teardown and reserve wrappers. */
typedef struct GtCoreReserveState {
    GtObjectPrefix header;      /* +0x00 */
    u8 reserved_14[0x14];       /* +0x14 */
    GtCoreSlotObject slot_28;   /* +0x28 */
    u8 field_30[0x1d0];         /* +0x30 */
    u32 field_200;              /* +0x200 */
    u32 field_204;              /* +0x204 */
    GT_PTR32(GtObjectPrefix) slot_208;   /* +0x208 */
    u8 reserved_20c[4];         /* +0x20c */
} GtCoreReserveState;

/* Small lock state cleared by 0x0013988. */
typedef struct GtCoreLockState {
    u32 field_00;           /* +0x00 */
    u32 field_04;           /* +0x04 */
    u32 field_08;           /* +0x08 */
    u32 field_0c;           /* +0x0c */
    u32 field_10;           /* +0x10 */
} GtCoreLockState;

/* Cpu-resume wrapper object (its +0 field names the wrapped object). */
typedef struct GtCoreCpuResumeState {
    GT_PTR32(void) object;           /* +0x00 */
} GtCoreCpuResumeState;

/* Core object with a child allocated at +0x14 (0x000206c0). */
typedef struct GtCoreChildObject {
    GtObjectPrefix header;  /* +0x00 */
    GT_PTR32(void) child;            /* +0x14 */
} GtCoreChildObject;

/* Temporary row built by 0x002910d0 and read at +0x14. */
typedef struct GtCoreBuiltRow {
    u8 reserved_00[0x14];   /* +0x00 */
    u32 field_14;           /* +0x14 */
} GtCoreBuiltRow;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(GtCoreObjectF0) == 0xf0, "GtCoreObjectF0 size");
_Static_assert(offsetof(GtCoreObjectF0, second_vtbl) == 0x38, "second_vtbl");
_Static_assert(offsetof(GtCoreObjectF0, field_e8) == 0xe8, "field_e8");
_Static_assert(offsetof(GtCoreObjectF0, field_ec) == 0xec, "field_ec");
_Static_assert(offsetof(GtCoreSlot18Object, field_18) == 0x18, "field_18");
_Static_assert(sizeof(GtCoreSlotObject) == 8, "GtCoreSlotObject size");
_Static_assert(sizeof(GtCoreReserveState) == 0x210, "GtCoreReserveState size");
_Static_assert(offsetof(GtCoreReserveState, slot_28) == 0x28, "slot_28");
_Static_assert(offsetof(GtCoreReserveState, field_30) == 0x30, "field_30");
_Static_assert(offsetof(GtCoreReserveState, field_200) == 0x200, "field_200");
_Static_assert(offsetof(GtCoreReserveState, field_204) == 0x204, "field_204");
_Static_assert(offsetof(GtCoreReserveState, slot_208) == 0x208, "slot_208");
_Static_assert(sizeof(GtCoreLockState) == 0x14, "GtCoreLockState size");
_Static_assert(offsetof(GtCoreLockState, field_10) == 0x10, "field_10");
_Static_assert(offsetof(GtCoreChildObject, child) == 0x14, "GtCoreChildObject.child");
_Static_assert(offsetof(GtCoreBuiltRow, field_14) == 0x14, "GtCoreBuiltRow.field_14");
#endif

extern void core_base_ctor_00167df8(void *object);
extern u32 core_insert_00165190(GtObjectPrefix *owner, void *slot);
extern u32 core_ctor_0010ba6c(void *slot);
extern const u8 core_vtable_004b5ef0[];
extern const u8 core_vtable_004b6128[];
extern const u8 core_vtable_004b6148[];
extern const u8 core_vtable_004b6380[];
extern const u8 core_vtable_004b5550[];
extern const u8 core_vtable_004b5788[];
extern const u8 core_vtable_004b9cd8[];
extern const u8 core_vtable_004b8d10[];
extern const u8 core_vtable_004b9458[];

/* Wrapper helpers used by the factory/teardown wrappers. */
extern u32 core_guard_00324dcc(GtCoreReserveState *self);
extern u32 core_guard_00324dc4(GtCoreReserveState *self);
extern u32 core_lookup_001b94dc(u32 value);
extern void core_slot_init_00007ec4(GtCoreSlotObject *slot, u32 value);
extern void core_sub_clear_00065988(void *slot);
extern u32 core_tail_00272aa0(void *slot);
extern void core_lock_003304e0(GtCoreReserveState *self);
extern u32 core_unlock_0033057c(GtCoreReserveState *self);
extern void core_lock_apply_0006578c(void *slot, u32 value);
extern u32 core_lock_query_000653cc(void *slot, u32 a, u32 b);
extern void core_lock_set_000653c4(void *slot, u32 flag);
extern u32 core_release_slot_002579ec(void *slot);
extern void core_destroy_000657e8(void *slot);
extern void core_destroy_slot_00007ee8(GtCoreSlotObject *slot);
extern void core_wait_0032a434(GtCoreCpuResumeState *self, u32 value);
extern void core_wait_00332264(void *object, u32 value);
extern void core_wait_00001c70(void);
extern u32 core_wait_00315fa4(void);
extern void core_wait_00315f10(u32 value, u32 *context, u32 zero);
extern void core_cpu_noarg_0031a278(void);
extern void core_cpu_noarg_00319f7c(void);
extern void core_cpu_noarg_0032a250(void);
extern void core_cpu_noarg_003272e4(void);
extern void core_lock_init_00331254(s32);
extern u32 core_counter_004decec;
extern u32 core_alloc_0036061c(u32 size);
extern u32 core_global_004deacc;
extern u32 core_global_004dead0;

/* Event/dispatch wrappers in this folder. */
extern u32 core_create_00001cf4(GtObjectPrefix *self);
extern void core_attach_0029f040(u32 list, GtObjectPrefix *self);
extern void core_cleanup_000049d4(GtObjectPrefix *self);
extern u32 core_finish_000032f8(GtObjectPrefix *self);
extern void core_event_chain_000017cc(GtObjectPrefix *self, u32 value);
extern void core_event_chain_00001b1c(GtObjectPrefix *self, u32 value);
extern void core_event_step_00001774(void);
extern void core_event_step_00001b88(void);
extern void core_event_step_00001b90(void);
extern void core_event_step_002bebd8(void);
extern void core_event_step_000017a8(void);
extern void core_event_step_00001578(void);
extern void core_event_step_000017f8(void);
extern void core_event_step_002b8e2c(void);
extern void core_event_finish_002c0398(void);

/* Remaining core wrapper callees. */
extern void core_ctor_000165b4(void *object, u32 argument);
extern void *core_sub_alloc_0035e344(u32 size);
extern void core_sub_ctor_000585c0(void *object);
extern void core_tail_0000051c(u32 a0, u32 a1, u32 a2, u32 a3);
extern void *core_wrap_serve_ret_00017bf4(u32 value);
extern u32 core_size_of_00016a44(void *value);
extern void core_buffer_build_002910d0(void *dst, u32 zero, u32 size, u32 arg);
extern void core_buffer_apply_000170d8(void *object, u32 value);
extern void core_insert_ref_00272abc(GtObjectPrefix *owner, void *slot);

const u8 *fn_00006574(GtObjectPrefix *self);
const u8 *fn_00007c34(GtObjectPrefix *self);
const u8 *fn_00007d18(GtObjectPrefix *self);
u32 fn_000067c4(GtObjectPrefix *owner);
const u8 *fn_000096ac(GtObjectPrefix *self);
const u8 *or_reserve_aa8c_call_callee(GtCoreSlotObject *slot, u32 value);
u32 or_reserve_aa8c_call_caller(GtCoreReserveState *self, u32 value);
u32 or_reserve_aa8c_call_caller_7fc8(GtCoreReserveState *self, u32 value);
u32 fn_00031978(GtObjectPrefix *self);
u32 fn_000319ac(GtObjectPrefix *self);
u32 fn_str_creategamerec_caller(GtObjectPrefix *self);
void fn_str_gt5m_np_passp_callee(u32 a0, u32 a1, u32 a2, u32 a3);
void fn_str_system_002b8e_caller(GtObjectPrefix *self, u32 value);
void wrap_scekernelcpures_caller(GtCoreCpuResumeState *self, u32 value);
void wrap_scekernelcpures_caller_17cc(void);
u32 wrap_scekerneldeletelwmutex(GtCoreReserveState *self);
u32 wrap_scekerneldeletelwmutex_7f34(GtCoreReserveState *self);
void wrap_scekernellocklw_callee(GtCoreLockState *state);
u32 wrap_scekernellocklw_caller_7a98(GtCoreReserveState *self, u32 value);
u32 wrap_scekernellocklw_caller_7b38(GtCoreReserveState *self, u32 *p, u32 *q);
u32 wrap_scekernellocklw_caller_7bf4(GtCoreReserveState *self, u32 flag);
u32 wrap_scekernellocklw_caller_b734_2(u32 value1);
void wrap_sysmemuserforus_caller_0530(GtObjectPrefix *owner, u32 argument);
void wrap_sysmemuserforus_caller_06c0(GtObjectPrefix *self);
void wrap_sysmemuserforus_caller_1694(GtObjectPrefix *owner, u32 argument);
void wrap_sysmemuserforus_caller_6664(GtObjectPrefix *owner, u32 argument);
u32 wrap_sysmemuserforus_caller_6708(GtObjectPrefix *owner, u32 argument);
GtObjectPrefix *wrap_sysmemuserforus_caller_8240(GtObjectPrefix *owner, u32 value);
u32 wrap_sysmemuserforus_caller_baf8(u32 value);

/* Core float-quad holder and its four floats at +0x08..+0x14. */
typedef struct GtCoreQuad {
    u8 reserved_00[8];      /* +0x00 */
    float field_08;         /* +0x08 */
    float field_0c;         /* +0x0c */
    float field_10;         /* +0x10 */
    float field_14;         /* +0x14 */
} GtCoreQuad;

typedef struct GtCoreQuadHolder {
    u8 reserved_00[0x118];  /* +0x00 */
    GT_PTR32(GtCoreQuad) quad;       /* +0x118 */
} GtCoreQuadHolder;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(GtCoreQuad) == 0x18, "GtCoreQuad size");
_Static_assert(offsetof(GtCoreQuad, field_14) == 0x14, "GtCoreQuad.field_14");
_Static_assert(offsetof(GtCoreQuadHolder, quad) == 0x118, "GtCoreQuadHolder.quad");
#endif

void fn_00005b8c(GtCoreQuadHolder *holder, float x, float y, float z, float w);
void fn_0001bc80(void);
u32 wrap_sysmemuserforus_caller_f330(void *slot);
u32 wrap_sysmemuserforus_caller_66c4(void *slot);

/* Global lwmutex and the two refcounted holder slots swapped by 0x0001ca54/0x0001cb68. */
extern u8 r1_core_lwmutex_004deae0[];
extern GT_PTR32(GtObjectPrefix) r1_core_holder_004deadc;
extern GT_PTR32(GtObjectPrefix) r1_core_holder_004dead8;

/* Void* overloads of the lock/refcount callees (same EBOOT addresses as the typed versions). */
extern void core_mutex_lock_003304e0(void *mutex);
extern u32 core_mutex_unlock_0033057c(void *mutex);
extern void core_ref_retain_00257a08(void *object);
extern void core_ref_release_00257930(void *object);
extern void core_callee_0020c5b8(void *self);

/* Object with a flag word at +0x60 and a clearable override word at +0x78 (0x00031300). */
typedef struct GtFlagClearState {
    u8 reserved_00[0x60];   /* +0x00 */
    u32 flags_60;           /* +0x60 */
    u8 pad_64[0x14];        /* +0x64 .. +0x78 */
    u32 field_78;           /* +0x78 */
} GtFlagClearState;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(offsetof(GtFlagClearState, flags_60) == 0x60, "flags_60");
_Static_assert(offsetof(GtFlagClearState, field_78) == 0x78, "field_78");
#endif

void wrap_scekernellocklw_caller_ca54(GtObjectPrefix *new_object);
u32 wrap_scekernellocklw_caller_cb68(GtObjectPrefix *new_object);
GtObjectPrefix *wrap_scekernellocklw_caller_cac0(void);
GtObjectPrefix *wrap_scekernellocklw_caller_cb14(void);
void fn_00031300(GtFlagClearState *self);

#endif
