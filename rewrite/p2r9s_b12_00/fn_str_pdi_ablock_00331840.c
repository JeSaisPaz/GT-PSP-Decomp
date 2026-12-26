/* GT PSP EBOOT 0x00331840 - memalign of the game's heap. Requests of up to 43 size classes are cut from
 * slabs; larger ones get a slab of their own. Slab descriptors live in 4 KiB pages of 0x91, and every
 * slab's address range is kept in a sorted index (0x3316c8) that free (0x331254) searches. */
#include "p2r9s_b12_00.h"
#include "../include/gt_div.h"

#define HEAP_CLASSES 0x2b
#define HEAP_PAGE_SLABS 0x91

typedef struct HeapSlab HeapSlab;
typedef struct HeapPage HeapPage;

struct __attribute__((may_alias)) HeapSlab {
  GT_PTR32(HeapPage) page;
  GT_PTR32(HeapSlab) prev;
  GT_PTR32(HeapSlab) next;
  s32 block_id;
  GT_PTR32(void) free_chunk; /* each free chunk starts with a pointer to the next one */
  u16 size_class;
  u16 bytes; /* 0 for a slab outside the size classes */
  u16 chunks;
  u16 free_chunks;
};

struct __attribute__((may_alias)) HeapPage {
  GT_PTR32(HeapPage) prev;
  GT_PTR32(HeapPage) next;
  GT_PTR32(HeapSlab) free_slab;
  s32 block_id;
  s32 free_slabs;
  HeapSlab slabs[HEAP_PAGE_SLABS];
};
_Static_assert(sizeof(HeapSlab) == 0x1c, "HeapSlab size");
_Static_assert(offsetof(HeapPage, slabs) == 0x14, "HeapPage slabs");

typedef struct __attribute__((may_alias)) {
  GT_PTR32(HeapPage) pages; /* with free slab descriptors */
  GT_PTR32(HeapPage) used_pages;
  GT_PTR32(HeapSlab) partial[HEAP_CLASSES + 1];
  GT_PTR32(HeapSlab) full[HEAP_CLASSES + 1];
} Heap;
_Static_assert(offsetof(Heap, full) == 0xb8, "Heap full");

typedef struct __attribute__((may_alias)) {
  GT_PTR32(HeapSlab) slab;
  u32 start;
  u32 end;
} HeapRange;

#define HEAP ((Heap *) (void *) gen_arru8_005652a0)
#define CLASS_CHUNK(c) (((const u16 *) gen_arru16_0048fb4c)[c])
#define CLASS_SLABS ((s32 *) gen_arrs32_00565410)
#define ALIGN_UP(x, a) (((x) + ((a) - 1u)) & ~((a) - 1u))

/* gen_data_004dcda4: slabs up to this size are placed at the low end of memory */

/* A descriptor page from the system, all of its slabs on the free list; 0 when memory is full. */
static HeapPage *heap_new_page(void)
{
  u32 address = 0;
  HeapPage *page;
  s32 i;
  s32 id = FUN_0033164c(gen_str_004b1518, 1, 0x1000, 0);

  if (id <= 0)
  {
    return 0;
  }
  SysMemUserForUser_0xdb83a952_00476950(id, &address);
  page = (HeapPage *) gt_ptr_from_u32(address);
  FUN_00332018(page, 0, 0xff0);
  GT_STORE_P(page->free_slab, &page->slabs[0]);
  page->block_id = id;
  page->free_slabs = HEAP_PAGE_SLABS;
  for (i = 0; i != HEAP_PAGE_SLABS; i++)
  {
    GT_STORE_P(page->slabs[i].page, page);
    GT_STORE_P(page->slabs[i].prev, i == 0 ? 0 : &page->slabs[i - 1]);
    GT_STORE_P(page->slabs[i].next, i == HEAP_PAGE_SLABS - 1 ? 0 : &page->slabs[i + 1]);
  }
  GT_STORE_P(HEAP->pages, page);
  return page;
}

/* A slab for `size` bytes, first on its class's partial list; 0 when memory is full. */
static HeapSlab *heap_new_slab(s32 size_class, u32 size)
{
  HeapPage *page = GT_LOAD_P(HeapPage, HEAP->pages);
  HeapSlab *slab;
  HeapSlab *next;
  u32 address = 0;
  u32 chunk = size;
  u32 bytes = size;
  u32 count;
  u32 i;
  s32 id;

  if (page == 0 && (page = heap_new_page()) == 0)
  {
    return 0;
  }
  if (size_class < HEAP_CLASSES)
  {
    u32 grown = (u32) CLASS_SLABS[size_class] + 2u; /* later slabs of a class are larger */

    chunk = CLASS_CHUNK(size_class);
    bytes = grown < 0x21u ? grown << 10 : 0x8000u;
    if (bytes < chunk * 2u)
    {
      chunk = size;
    }
    if (bytes < chunk)
    {
      bytes = chunk;
    }
  }
  count = gt_udiv(bytes, chunk);
  bytes = ALIGN_UP(chunk * count, 0x100u);
  id = FUN_0033164c(gen_str_004b1524, gen_data_004dcda4 >= bytes, bytes, 0);
  if (id <= 0)
  {
    return 0;
  }
  SysMemUserForUser_0xdb83a952_00476950(id, &address);
  for (i = 0; i + 1u < count; i++)
  {
    *(u32 *) gt_ptr_from_u32(address + i * chunk) = address + (i + 1u) * chunk;
  }
  *(u32 *) gt_ptr_from_u32(address + i * chunk) = 0;

  slab = GT_LOAD_P(HeapSlab, page->free_slab);
  next = GT_LOAD_P(HeapSlab, slab->next);
  GT_STORE_P(page->free_slab, next);
  if (next != 0)
  {
    GT_STORE_P(next->prev, 0);
  }
  GT_STORE_P(slab->prev, 0);
  GT_STORE_P(slab->next, 0);
  slab->block_id = id;
  GT_STORE_P(slab->free_chunk, gt_ptr_from_u32(address));
  slab->bytes = size_class < HEAP_CLASSES ? (u16) bytes : 0;
  slab->free_chunks = (u16) count;
  slab->size_class = (u16) size_class;
  slab->chunks = (u16) count;
  GT_STORE_P(HEAP->partial[size_class], slab);

  if (--page->free_slabs == 0)
  {
    HeapPage *before = GT_LOAD_P(HeapPage, page->prev);
    HeapPage *after = GT_LOAD_P(HeapPage, page->next);

    if (before == 0)
    {
      GT_STORE_P(HEAP->pages, after);
    }
    else
    {
      GT_STORE_P(before->next, after);
    }
    if (after != 0)
    {
      GT_STORE_P(after->prev, before);
    }
    after = GT_LOAD_P(HeapPage, HEAP->used_pages);
    GT_STORE_P(HEAP->used_pages, page);
    GT_STORE_P(page->prev, 0);
    GT_STORE_P(page->next, after);
    if (after != 0)
    {
      GT_STORE_P(after->prev, page);
    }
  }
  if (size_class < HEAP_CLASSES)
  {
    CLASS_SLABS[size_class]++;
  }
  return slab;
}

/* One chunk of the class, from its first partial slab or a new one; 0 when memory is full. */
static u32 heap_take_chunk(s32 size_class, u32 size)
{
  HeapSlab *slab = GT_LOAD_P(HeapSlab, HEAP->partial[size_class]);
  u32 fresh = slab == 0;
  u32 bytes;
  u32 chunk;

  if (fresh && (slab = heap_new_slab(size_class, size)) == 0)
  {
    return 0;
  }
  bytes = size_class < HEAP_CLASSES ? slab->bytes : ALIGN_UP(size, 0x100u);
  chunk = gt_u32_from_ptr(GT_LOAD_P(void, slab->free_chunk));
  GT_STORE_P(slab->free_chunk, gt_ptr_from_u32(*(u32 *) gt_ptr_from_u32(chunk)));
  if (fresh)
  {
    HeapRange range;
    u32 index_page = 0;
    s32 at;

    GT_STORE_P(range.slab, slab);
    range.start = chunk;
    range.end = chunk + bytes;
    at = FUN_00330fd4(&index_page, HEAP, chunk);
    if (fn_str_pdi_ublock_003316c8(HEAP, gt_ptr_from_u32(index_page), ~at, &range) == 0)
    {
      FUN_00330e44(HEAP, size_class, slab);
      return 0;
    }
  }
  if (--slab->free_chunks == 0)
  {
    HeapSlab *before = GT_LOAD_P(HeapSlab, slab->prev);
    HeapSlab *after = GT_LOAD_P(HeapSlab, slab->next);

    if (before == 0)
    {
      GT_STORE_P(HEAP->partial[size_class], after);
    }
    else
    {
      GT_STORE_P(before->next, after);
    }
    if (after != 0)
    {
      GT_STORE_P(after->prev, before);
    }
    after = GT_LOAD_P(HeapSlab, HEAP->full[size_class]);
    GT_STORE_P(HEAP->full[size_class], slab);
    GT_STORE_P(slab->prev, 0);
    GT_STORE_P(slab->next, after);
    if (after != 0)
    {
      GT_STORE_P(after->prev, slab);
    }
  }
  return chunk;
}

void *fn_str_pdi_ablock_00331840(u32 align, u32 size)
{
  s32 size_class;
  u32 chunk;
  u32 slack = 0; /* extra bytes so that an aligned address fits into the chunk */

  FUN_003304e0(gen_arru8_00565278);
  if (size == 0)
  {
    size = 1;
  }
  if (align < 4)
  {
    align = 4;
  }
  if ((align & (align - 1u)) != 0)
  {
    align = 1u << ((32u - GenClz(align - 1u)) & 31u);
  }
  if ((size & 15u) == 0 && align < 16)
  {
    align = 16;
  }
  if (size < align)
  {
    size = align;
  }
  else if (align < size)
  {
    size = ALIGN_UP(size, align < 16 ? align : 16u);
  }
  size_class = (s32) FUN_00330de0(size);
  if (align > 0x100)
  {
    slack = align - 0x100u;
  }
  else if (size_class < HEAP_CLASSES)
  {
    chunk = CLASS_CHUNK(size_class);
    if (chunk != ALIGN_UP(chunk, align) && chunk + 4u < size + align)
    {
      slack = align - 4u;
    }
  }
  if (slack != 0)
  {
    size += slack;
    size_class = (s32) FUN_00330de0(size);
  }
  chunk = heap_take_chunk(size_class, size);
  if (chunk != 0)
  {
    chunk = ALIGN_UP(chunk, align);
  }
  FUN_0033057c(gen_arru8_00565278);
  return gt_ptr_from_u32(chunk);
}
