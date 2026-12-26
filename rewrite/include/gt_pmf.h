/* psp-gcc pointer-to-member-function calls (G++ 4 layout on MIPS): a PMF is a code word and an
 * adjust word. The receiver is object + (adjust >> 1); when adjust bit 0 is set the code word is a
 * byte offset into the receiver's vtable instead of an address.
 * Used by the generated getter-chain functors (gen_pmf_*), whose descriptor holds two PMFs. */
#ifndef GT_PMF_H
#define GT_PMF_H

#include "gt_types.h"

typedef struct GtPmf { u32 function; u32 adjust; } GtPmf;

/* first PMF at +0x14, second right after it at +0x1c */
typedef struct GtPmfChain { u8 pad_00[0x14]; GtPmf first; GtPmf second; } GtPmfChain;
/* first PMF at +0x14, second at +0x24 */
typedef struct GtPmfGetSet { u8 pad_00[0x14]; GtPmf first; u8 pad_1c[8]; GtPmf second; } GtPmfGetSet;

typedef void *(*GtPmfGetFn)(void *receiver);
typedef void (*GtPmfSetFloatFn)(void *receiver, float value);
typedef void (*GtPmfSretFn)(void *out, void *receiver);

static inline void *gt_pmf_receiver(void *object, const GtPmf *pmf)
{
    return (u8 *)object + ((s32)pmf->adjust >> 1);
}

/* code address of the member the PMF names, for the receiver gt_pmf_receiver() returned */
static inline void *gt_pmf_code(void *receiver, const GtPmf *pmf)
{
    if ((pmf->adjust & 1u) != 0u) {
        const u8 *vtable = (const u8 *)gt_ptr_from_u32(*(const u32 *)receiver);
        return gt_ptr_from_u32(*(const u32 *)(const void *)(vtable + pmf->function));
    }
    return gt_ptr_from_u32(pmf->function);
}

/* receiver->*pmf() for a member that returns a pointer */
static inline void *gt_pmf_get(void *object, const GtPmf *pmf)
{
    void *receiver = gt_pmf_receiver(object, pmf);
    return ((GtPmfGetFn)gt_pmf_code(receiver, pmf))(receiver);
}

_Static_assert(__builtin_offsetof(GtPmfChain, second) == 0x1c, "GtPmfChain.second");
_Static_assert(__builtin_offsetof(GtPmfGetSet, second) == 0x24, "GtPmfGetSet.second");

#endif
