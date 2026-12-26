#ifndef R8_STATIC_GUARD_H
#define R8_STATIC_GUARD_H

#include "../include/gt_types.h"

typedef struct R8SgSlot { GT_PTR32(const u8) ctor; } R8SgSlot;
#ifdef __mips__
_Static_assert(sizeof(R8SgSlot) == 4, "R8SgSlot size");
#endif
extern s32 r8_sg_acquire_0036041c(const u8 *flag);
extern void r8_sg_release_00360494(u8 *flag);

extern u8 r8_sg_flag_005729e8;
extern R8SgSlot r8_sg_slot_005729f0;
extern const u8 r8_sg_ctor_004c16d8[];
extern u8 r8_sg_flag_005729e0;
extern R8SgSlot r8_sg_slot_005729f4;
extern const u8 r8_sg_ctor_004c1708[];
extern u8 r8_sg_flag_00572a18;
extern R8SgSlot r8_sg_slot_00572a20;
extern const u8 r8_sg_ctor_004c2768[];
extern u8 r8_sg_flag_00573108;
extern R8SgSlot r8_sg_slot_00573110;
extern const u8 r8_sg_ctor_004ccd58[];
extern u8 r8_sg_flag_00573118;
extern R8SgSlot r8_sg_slot_00573120;
extern const u8 r8_sg_ctor_004ccd88[];
extern u8 r8_sg_flag_00573128;
extern R8SgSlot r8_sg_slot_00573130;
extern const u8 r8_sg_ctor_004ccdb8[];
extern u8 r8_sg_flag_00573148;
extern R8SgSlot r8_sg_slot_00573150;
extern const u8 r8_sg_ctor_004cde00[];
extern u8 r8_sg_flag_00573170;
extern R8SgSlot r8_sg_slot_00573178;
extern const u8 r8_sg_ctor_004cde80[];
extern u8 r8_sg_flag_00573198;
extern R8SgSlot r8_sg_slot_005731a0;
extern const u8 r8_sg_ctor_004d2660[];
extern u8 r8_sg_flag_005731a8;
extern R8SgSlot r8_sg_slot_005731b0;
extern const u8 r8_sg_ctor_004d2940[];
extern u8 r8_sg_flag_005731c8;
extern R8SgSlot r8_sg_slot_00573238;
extern const u8 r8_sg_ctor_004d29e8[];
extern u8 r8_sg_flag_00573240;
extern R8SgSlot r8_sg_slot_00573248;
extern const u8 r8_sg_ctor_004d2a70[];
extern u8 r8_sg_flag_00573250;
extern R8SgSlot r8_sg_slot_00573258;
extern const u8 r8_sg_ctor_004d2af8[];
extern u8 r8_sg_flag_00573260;
extern R8SgSlot r8_sg_slot_00573268;
extern const u8 r8_sg_ctor_004d2cf0[];
extern u8 r8_sg_flag_00573270;
extern R8SgSlot r8_sg_slot_00573278;
extern const u8 r8_sg_ctor_004d3018[];
extern u8 r8_sg_flag_00573330;
extern R8SgSlot r8_sg_slot_00573338;
extern const u8 r8_sg_ctor_004d39b0[];
extern u8 r8_sg_flag_00573340;
extern R8SgSlot r8_sg_slot_00573348;
extern const u8 r8_sg_ctor_004d3b20[];

R8SgSlot *r8_static_guard_003d70dc(void);
R8SgSlot *r8_static_guard_003d7154(void);
R8SgSlot *r8_static_guard_003dbf18(void);
R8SgSlot *r8_static_guard_004150e4(void);
R8SgSlot *r8_static_guard_004151b4(void);
R8SgSlot *r8_static_guard_004152b0(void);
R8SgSlot *r8_static_guard_004168f0(void);
R8SgSlot *r8_static_guard_00417714(void);
R8SgSlot *r8_static_guard_00438b88(void);
R8SgSlot *r8_static_guard_00439510(void);
R8SgSlot *r8_static_guard_00439748(void);
R8SgSlot *r8_static_guard_00439898(void);
R8SgSlot *r8_static_guard_004399e8(void);
R8SgSlot *r8_static_guard_00439c4c(void);
R8SgSlot *r8_static_guard_0043b108(void);
R8SgSlot *r8_static_guard_00445bb0(void);
R8SgSlot *r8_static_guard_0044862c(void);

#endif
