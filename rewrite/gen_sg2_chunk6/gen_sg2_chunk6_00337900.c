/* GT PSP EBOOT 0x00337900 - interval list merge/split */
#include "gen_sg2_chunk6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

typedef struct IntervalNode_00337900 IntervalNode_00337900;
struct __attribute__((may_alias)) IntervalNode_00337900 {
  GT_PTR32(IntervalNode_00337900) next;
  GT_PTR32(IntervalNode_00337900) prev;
  u8 flag;
  u8 pad_9[3];
  u32 start;
  u32 end;
  GT_PTR32(u8) bits;
  s32 len;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(IntervalNode_00337900, flag) == 0x8, "IntervalNode.flag");
_Static_assert(offsetof(IntervalNode_00337900, start) == 0xc, "IntervalNode.start");
_Static_assert(offsetof(IntervalNode_00337900, end) == 0x10, "IntervalNode.end");
_Static_assert(offsetof(IntervalNode_00337900, bits) == 0x14, "IntervalNode.bits");
_Static_assert(offsetof(IntervalNode_00337900, len) == 0x18, "IntervalNode.len");
#endif

typedef struct ListHead_00337900 {
  GT_PTR32(IntervalNode_00337900) next;
  GT_PTR32(IntervalNode_00337900) prev;
} ListHead_00337900;

static IntervalNode_00337900 *alloc_interval_node(u8 flag, u32 start, u32 end, const u8 *src_bits, s32 len)
{
  IntervalNode_00337900 *node;
  u8 * volatile chk_p;
  s32 i;
  node = (IntervalNode_00337900 *) gen_callee_453697_00331da0(0x1c);
  chk_p = ((u8 *) node) + 8;
  if (chk_p != 0)
  {
    node->flag = flag;
    node->start = start;
    node->end = end;
    GT_STORE_P(node->bits , 0);
    node->len = len;
    if (0 < len)
    {
      GT_STORE_P(node->bits , gen_callee_p_0036061c((u32) len));
      if (0 < node->len)
      {
        for (i = 0; i < node->len; i = i + 1)
        {
          GT_LOAD_P(u8, node->bits)[i] = src_bits[i];
        }
      }
    }
  }
  return node;
}

static u8 *copy_bits_00337900(const u8 *src, s32 len)
{
  u8 *dst;
  s32 i;
  if (len <= 0)
  {
    return 0;
  }
  dst = gen_callee_p_0036061c((u32) len);
  for (i = 0; i < len; i = i + 1)
  {
    dst[i] = src[i];
  }
  return dst;
}

static void push_or_bits_00337900(ListHead_00337900 *dst_list, u32 start, u32 end, const u8 *bits_a, const u8 *bits_b, s32 len)
{
  u8 *merged;
  u8 *copied;
  IntervalNode_00337900 *node;
  s32 i;
  merged = 0;
  copied = 0;
  if (0 < len)
  {
    merged = gen_callee_p_0036061c((u32) len);
    for (i = 0; i < len; i = i + 1)
    {
      merged[i] = bits_b[i];
    }
    for (i = 0; i < len; i = i + 1)
    {
      merged[i] = (u8) (merged[i] | bits_a[i]);
    }
    copied = gen_callee_p_0036061c((u32) len);
    for (i = 0; i < len; i = i + 1)
    {
      copied[i] = merged[i];
    }
  }
  node = alloc_interval_node(0, start, end, copied, len);
  gen_callee_d07590_00358078(node, dst_list);
  if (copied != 0)
  {
    gen_callee_116877_0035dfc0(copied);
  }
  if (merged != 0)
  {
    gen_callee_116877_0035dfc0(merged);
  }
}

void gen_sg2_chunk6_00337900(s32 *object, GenObj_sg2_chunk6_arg1_4c3063 *object2)
{
  ListHead_00337900 *list_in;
  ListHead_00337900 list80;
  ListHead_00337900 list78;
  ListHead_00337900 list70;
  ListHead_00337900 list68;
  ListHead_00337900 list60;
  IntervalNode_00337900 *node;
  IntervalNode_00337900 *node48;
  IntervalNode_00337900 *node4c;
  IntervalNode_00337900 *node50;
  u8 *tmp_bits;
  u32 a_start;
  u32 a_end;
  u32 b_start;
  u32 b_end;

  list_in = (ListHead_00337900 *) (void *) object;
  GT_STORE_P(list80.next , (IntervalNode_00337900 *) (void *) &list80);
  GT_STORE_P(list80.prev , (IntervalNode_00337900 *) (void *) &list80);
  node = alloc_interval_node(object2->f_0, object2->f_4, object2->f_8, GT_LOAD_P(u8, object2->f_c_bytes), object2->f_10_len);
  gen_callee_d07590_00358078(node, &list80);

  if (GT_LOAD_P(IntervalNode_00337900, list_in->next) != (IntervalNode_00337900 *) (void *) list_in)
  {
    GT_STORE_P(list78.next , (IntervalNode_00337900 *) (void *) &list78);
    GT_STORE_P(list78.prev , (IntervalNode_00337900 *) (void *) &list78);
    node48 = GT_LOAD_P(IntervalNode_00337900, list_in->next);
    do
    {
      GT_STORE_P(list70.next , (IntervalNode_00337900 *) (void *) &list70);
      GT_STORE_P(list70.prev , (IntervalNode_00337900 *) (void *) &list70);
      node = alloc_interval_node(node48->flag, node48->start, node48->end, GT_LOAD_P(u8, node48->bits), node48->len);
      gen_callee_d07590_00358078(node, &list70);

      GT_STORE_P(list68.next , (IntervalNode_00337900 *) (void *) &list68);
      GT_STORE_P(list68.prev , (IntervalNode_00337900 *) (void *) &list68);
      node4c = GT_LOAD_P(IntervalNode_00337900, list80.next);
      if (node4c != (IntervalNode_00337900 *) (void *) &list80)
      {
        do
        {
          GT_STORE_P(list60.next , (IntervalNode_00337900 *) (void *) &list60);
          GT_STORE_P(list60.prev , (IntervalNode_00337900 *) (void *) &list60);
          node50 = GT_LOAD_P(IntervalNode_00337900, list70.next);
          if (node50 != (IntervalNode_00337900 *) (void *) &list70)
          {
            do
            {
              a_start = node4c->start;
              b_start = node50->start;
              if (((s32) b_start) < ((s32) a_start))
              {
                if (((s32) (node50->end)) < ((s32) a_start))
                {
                  node = alloc_interval_node(node4c->flag, node4c->start, node4c->end, GT_LOAD_P(u8, node4c->bits), node4c->len);
                  gen_callee_d07590_00358078(node, &list68);
                  node = alloc_interval_node(node50->flag, node50->start, node50->end, GT_LOAD_P(u8, node50->bits), node50->len);
                  gen_callee_78d220_00358078(node, &list60);
                }
                else if ((s32) node4c->end < (s32) node50->end)
                {
                  tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node50->bits), node50->len);
                  node = alloc_interval_node(0, b_start, a_start - 1U, tmp_bits, node50->len);
                  gen_callee_d07590_00358078(node, &list60);
                  if (tmp_bits != 0)
                  {
                    gen_callee_116877_0035dfc0(tmp_bits);
                  }
                  a_end = node4c->end;
                  b_end = node50->end;
                  tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node50->bits), node50->len);
                  node = alloc_interval_node(0, a_end + 1U, b_end, tmp_bits, node50->len);
                  gen_callee_d07590_00358078(node, &list60);
                  if (tmp_bits != 0)
                  {
                    gen_callee_116877_0035dfc0(tmp_bits);
                  }
                  push_or_bits_00337900(&list78, node4c->start, node4c->end, GT_LOAD_P(u8, node4c->bits), GT_LOAD_P(u8, node50->bits), node50->len);
                }
                else
                {
                  tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node50->bits), node50->len);
                  node = alloc_interval_node(0, b_start, a_start - 1U, tmp_bits, node50->len);
                  gen_callee_d07590_00358078(node, &list60);
                  if (tmp_bits != 0)
                  {
                    gen_callee_116877_0035dfc0(tmp_bits);
                  }
                  push_or_bits_00337900(&list78, node4c->start, node50->end, GT_LOAD_P(u8, node4c->bits), GT_LOAD_P(u8, node50->bits), node50->len);
                  b_end = node50->end;
                  a_end = node4c->end;
                  if (((s32) b_end) < ((s32) a_end))
                  {
                    tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node4c->bits), node4c->len);
                    node = alloc_interval_node(0, b_end + 1U, a_end, tmp_bits, node4c->len);
                    gen_callee_d07590_00358078(node, &list68);
                    if (tmp_bits != 0)
                    {
                      gen_callee_116877_0035dfc0(tmp_bits);
                    }
                  }
                }
              }
              else
              {
                a_end = node4c->end;
                if (((s32) a_end) < ((s32) b_start))
                {
                  node = alloc_interval_node(node4c->flag, node4c->start, node4c->end, GT_LOAD_P(u8, node4c->bits), node4c->len);
                  gen_callee_d07590_00358078(node, &list68);
                  node = alloc_interval_node(node50->flag, node50->start, node50->end, GT_LOAD_P(u8, node50->bits), node50->len);
                  gen_callee_78d220_00358078(node, &list60);
                }
                else if (((s32) a_end) < ((s32) (node50->end)))
                {
                  if (((s32) a_start) < ((s32) b_start))
                  {
                    tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node4c->bits), node4c->len);
                    node = alloc_interval_node(0, a_start, b_start - 1U, tmp_bits, node4c->len);
                    gen_callee_d07590_00358078(node, &list68);
                    if (tmp_bits != 0)
                    {
                      gen_callee_116877_0035dfc0(tmp_bits);
                    }
                    a_end = node4c->end;
                  }
                  push_or_bits_00337900(&list78, node50->start, a_end, GT_LOAD_P(u8, node4c->bits), GT_LOAD_P(u8, node50->bits), node50->len);
                  a_end = node4c->end;
                  b_end = node50->end;
                  tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node50->bits), node50->len);
                  node = alloc_interval_node(0, a_end + 1U, b_end, tmp_bits, node50->len);
                  gen_callee_d07590_00358078(node, &list60);
                  if (tmp_bits != 0)
                  {
                    gen_callee_116877_0035dfc0(tmp_bits);
                  }
                }
                else
                {
                  if (((s32) a_start) < ((s32) b_start))
                  {
                    tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node4c->bits), node4c->len);
                    node = alloc_interval_node(0, a_start, b_start - 1U, tmp_bits, node4c->len);
                    gen_callee_d07590_00358078(node, &list68);
                    if (tmp_bits != 0)
                    {
                      gen_callee_116877_0035dfc0(tmp_bits);
                    }
                    a_end = node4c->end;
                  }
                  b_end = node50->end;
                  if (((s32) b_end) < ((s32) a_end))
                  {
                    tmp_bits = copy_bits_00337900(GT_LOAD_P(u8, node4c->bits), node4c->len);
                    node = alloc_interval_node(0, b_end + 1U, a_end, tmp_bits, node4c->len);
                    gen_callee_d07590_00358078(node, &list68);
                    if (tmp_bits != 0)
                    {
                      gen_callee_116877_0035dfc0(tmp_bits);
                    }
                    b_end = node50->end;
                  }
                  push_or_bits_00337900(&list78, node50->start, b_end, GT_LOAD_P(u8, node4c->bits), GT_LOAD_P(u8, node50->bits), node50->len);
                }
              }
              node50 = GT_LOAD_P(IntervalNode_00337900, node50->next);
            }
            while (node50 != (IntervalNode_00337900 *) (void *) &list70);
          }
          gen_callee_4acea3_0044e070(&list70, &list60);
          gen_callee_dc5757_0044e288(&list60);
          node4c = GT_LOAD_P(IntervalNode_00337900, node4c->next);
        }
        while (node4c != (IntervalNode_00337900 *) (void *) &list80);
      }
      gen_callee_4acea3_0044e070(&list80, &list68);
      if (GT_LOAD_P(IntervalNode_00337900, list70.next) != (IntervalNode_00337900 *) (void *) &list70)
      {
        gen_callee_17380f_00358018(&list78, GT_LOAD_P(IntervalNode_00337900, list70.next), &list70);
      }
      gen_callee_dc5757_0044e288(&list68);
      gen_callee_dc5757_0044e288(&list70);
      node48 = GT_LOAD_P(IntervalNode_00337900, node48->next);
    }
    while (node48 != (IntervalNode_00337900 *) (void *) list_in);
    gen_callee_4acea3_0044e070(list_in, &list78);
    gen_callee_dc5757_0044e288(&list78);
  }
  if (GT_LOAD_P(IntervalNode_00337900, list80.next) != (IntervalNode_00337900 *) (void *) &list80)
  {
    gen_callee_17380f_00358018(list_in, GT_LOAD_P(IntervalNode_00337900, list80.next), &list80);
  }
  gen_callee_dc5757_0044e288(&list80);
  return;
}
