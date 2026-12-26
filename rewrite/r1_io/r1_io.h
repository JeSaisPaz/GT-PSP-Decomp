/* Gran Turismo PSP EBOOT - Range 1 file/loader rewrites. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md). */
#ifndef GT_R1_IO_H
#define GT_R1_IO_H
#include "../r1_core/r1_common.h"

/* DOM node builder (0x00004f2c): out slot, two pass-through node/doc words, build flag,
 * optional row callback (5th arg arrives in t0; null for none). */
typedef void (*IoDomRowCallback)(void *out, void *source_slot);
extern void io_dom_node_build_00004f2c(void *out, u32 a1, u32 a2, u32 flag,
                                       IoDomRowCallback callback);
extern void io_slot_assign_00257ad8(void *slot, const void *value);
extern u32 io_slot_release_002579ec(void *slot);
extern void io_dom_row_callback_00004640(void *out, void *source_slot);
extern void io_dom_row_callback_000045b8(void *out, void *source_slot);

u32 mraceoperator_loadgh_callee_d8b4(GtObjectPrefix *self, void *argument);
void wrap_sceiodevctl_00d_caller(void);
void wrap_sceiodevctl_00d_caller_1af8(void);

u32 adhoc_init_0049D4_loadCarArray(void *self, u32 a1, u32 a2);
u32 adhoc_init_0049D4_loadCourseMap(void *self, u32 a1, u32 a2);
u32 adhoc_init_0049D4_loadCarMap(void *self, u32 a1, u32 a2);
u32 adhoc_init_0049D4_load_array(void *self, u32 a1, u32 a2);
u32 adhoc_init_0049D4_load_map_and_array(void *self, u32 a1, u32 a2);

#endif
