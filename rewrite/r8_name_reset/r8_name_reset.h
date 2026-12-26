#ifndef R8_NAME_RESET_H
#define R8_NAME_RESET_H

#include "../include/gt_types.h"

typedef struct R8NrVtbl { u32 slot[1]; } R8NrVtbl;
typedef struct R8NrString { GT_PTR32(const R8NrVtbl) vtbl; GT_PTR32(u8) text; } R8NrString;
#ifdef __mips__
_Static_assert(sizeof(R8NrString) == 8, "R8NrString size");
#endif
extern const R8NrVtbl r8_nr_vtbl_004c9990[];
extern u8 r8_nr_empty_00570fd0[];
extern s32 r8_nr_count_0035c804(void *count_field, s32 delta);
extern u32 r8_nr_free_0038142c(void *rep, void *scratch);
extern u32 r8_nr_tail_00360654(R8NrString *self);

u32 r8_name_reset_003e5a88(R8NrString *self);
u32 r8_name_reset_003e5afc(R8NrString *self);
u32 r8_name_reset_003e81a4(R8NrString *self);
u32 r8_name_reset_003e8208(R8NrString *self);
u32 r8_name_reset_003e827c(R8NrString *self);
u32 r8_name_reset_003e82e0(R8NrString *self);
u32 r8_name_reset_003e8354(R8NrString *self);
u32 r8_name_reset_003e83b8(R8NrString *self);
u32 r8_name_reset_003e842c(R8NrString *self);
u32 r8_name_reset_003e8490(R8NrString *self);
u32 r8_name_reset_003e8504(R8NrString *self);
u32 r8_name_reset_003e8568(R8NrString *self);
u32 r8_name_reset_003e85dc(R8NrString *self);
u32 r8_name_reset_003e8640(R8NrString *self);
u32 r8_name_reset_003e86b4(R8NrString *self);
u32 r8_name_reset_003e8718(R8NrString *self);
u32 r8_name_reset_003e878c(R8NrString *self);
u32 r8_name_reset_003e87f0(R8NrString *self);
u32 r8_name_reset_003e97f0(R8NrString *self);
u32 r8_name_reset_003e9854(R8NrString *self);
u32 r8_name_reset_003e98c8(R8NrString *self);
u32 r8_name_reset_003e992c(R8NrString *self);
u32 r8_name_reset_003eb868(R8NrString *self);
u32 r8_name_reset_003eb8cc(R8NrString *self);
u32 r8_name_reset_003eb940(R8NrString *self);
u32 r8_name_reset_003eb9a4(R8NrString *self);
u32 r8_name_reset_003efa10(R8NrString *self);
u32 r8_name_reset_003efa74(R8NrString *self);
u32 r8_name_reset_003f1534(R8NrString *self);
u32 r8_name_reset_003f1598(R8NrString *self);
u32 r8_name_reset_003f160c(R8NrString *self);
u32 r8_name_reset_003f1670(R8NrString *self);
u32 r8_name_reset_003f9374(R8NrString *self);
u32 r8_name_reset_00405434(R8NrString *self);
u32 r8_name_reset_00405498(R8NrString *self);
u32 r8_name_reset_00408b80(R8NrString *self);
u32 r8_name_reset_00408be4(R8NrString *self);
u32 r8_name_reset_00408c58(R8NrString *self);
u32 r8_name_reset_00408cbc(R8NrString *self);
u32 r8_name_reset_00408d30(R8NrString *self);
u32 r8_name_reset_00408d94(R8NrString *self);
u32 r8_name_reset_0040b4e4(R8NrString *self);
u32 r8_name_reset_0040b548(R8NrString *self);
u32 r8_name_reset_0040db58(R8NrString *self);
u32 r8_name_reset_0040dbbc(R8NrString *self);
u32 r8_name_reset_0040dc30(R8NrString *self);
u32 r8_name_reset_0040dc94(R8NrString *self);
u32 r8_name_reset_0040fcb0(R8NrString *self);
u32 r8_name_reset_0040fd14(R8NrString *self);

#endif
