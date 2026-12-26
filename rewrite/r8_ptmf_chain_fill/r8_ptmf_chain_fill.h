#ifndef R8_PTMF_CHAIN_FILL_H
#define R8_PTMF_CHAIN_FILL_H

#include "../include/gt_types.h"

typedef struct R8PcfObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R8PcfObject;
typedef struct R8PcfObjectBox { GT_PTR32(R8PcfObject) object; } R8PcfObjectBox;
typedef struct R8PcfSelf {
    u8 pad0[0x14];
    u32 first_function;
    u32 first_adjust;
    u32 second_function;
    u32 second_adjust;
} R8PcfSelf;
typedef struct R8PcfHolder { u32 words[4]; } R8PcfHolder;
_Static_assert(sizeof(R8PcfSelf) == 0x24, "R8PcfSelf size");
_Static_assert(sizeof(R8PcfHolder) == 16, "R8PcfHolder size");
typedef R8PcfObject *(*R8PcfFirstFn)(R8PcfObject *receiver, u32 function, R8PcfObject *object, u32 adjust);
typedef R8PcfObject *(*R8PcfSecondFn)(R8PcfObject *receiver, R8PcfObject *first);
typedef struct R8PcfFirstSlot { GT_FNPTR32(R8PcfFirstFn) fn; } __attribute__((packed)) R8PcfFirstSlot;
typedef struct R8PcfSecondSlot { GT_FNPTR32(R8PcfSecondFn) fn; } __attribute__((packed)) R8PcfSecondSlot;
extern void r8_pcf_assign_00257ad8(void *out, u32 value);
extern u32 r8_pcf_release_002579ec(u32 *holder);

extern void r8_pcf_fill_00388564(R8PcfHolder *holder, R8PcfObject *value);
extern void r8_pcf_fill_003e5040(R8PcfHolder *holder, R8PcfObject *value);
extern void r8_pcf_fill_003efbd0(R8PcfHolder *holder, R8PcfObject *value);
extern void r8_pcf_fill_003f3c30(R8PcfHolder *holder, R8PcfObject *value);
extern void r8_pcf_fill_0042d490(R8PcfHolder *holder, R8PcfObject *value);
extern void r8_pcf_fill_0042d550(R8PcfHolder *holder, R8PcfObject *value);

u32 r8_ptmf_chain_fill_003ee2dc(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003ee9ac(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003efc94(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003f0578(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003f433c(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003f6e80(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003f7e18(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003f99c0(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003fa104(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003fb174(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_003fc298(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_0040fec0(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_004197f8(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_0041a150(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_0042271c(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_00433078(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_00436410(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_004364dc(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_00436744(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);
u32 r8_ptmf_chain_fill_00436810(R8PcfSelf *self, void *out, const R8PcfObjectBox *slot);

#endif
