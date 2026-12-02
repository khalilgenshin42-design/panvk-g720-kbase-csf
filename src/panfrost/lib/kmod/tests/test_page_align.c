/*
 * Copyright © 2026 Collabora, Ltd.
 * SPDX-License-Identifier: MIT
 */

#include "lib/kmod/kbase_kmod_utils.h"

#include <stdio.h>

#define CHECK(name, condition)                                                \
   do {                                                                       \
      if (!(condition)) {                                                     \
         fprintf(stderr, "FAIL: %s\n", name);                                \
         return 1;                                                            \
      }                                                                       \
   } while (0)

int
main(void)
{
   const uint64_t page_size = 4096;
   const uint64_t max_aligned = UINT64_MAX - (page_size - 1);
   uint64_t aligned_size = UINT64_MAX;

   CHECK("zero size",
         kbase_kmod_align_size(0, page_size, &aligned_size) &&
         aligned_size == 0);
   CHECK("one byte",
         kbase_kmod_align_size(1, page_size, &aligned_size) &&
         aligned_size == page_size);
   CHECK("exact page",
         kbase_kmod_align_size(page_size, page_size, &aligned_size) &&
         aligned_size == page_size);
   CHECK("page plus one",
         kbase_kmod_align_size(page_size + 1, page_size, &aligned_size) &&
         aligned_size == 2 * page_size);
   CHECK("largest representable aligned size",
         kbase_kmod_align_size(max_aligned, page_size, &aligned_size) &&
         aligned_size == max_aligned);

   aligned_size = 0x1234;
   CHECK("reject first unrepresentable rounded size",
         !kbase_kmod_align_size(max_aligned + 1, page_size, &aligned_size) &&
         aligned_size == 0x1234);
   CHECK("reject UINT64_MAX",
         !kbase_kmod_align_size(UINT64_MAX, page_size, &aligned_size) &&
         aligned_size == 0x1234);
   CHECK("reject zero alignment",
         !kbase_kmod_align_size(1, 0, &aligned_size) &&
         aligned_size == 0x1234);
   CHECK("reject non-power-of-two alignment",
         !kbase_kmod_align_size(1, 3, &aligned_size) &&
         aligned_size == 0x1234);
   CHECK("reject null output",
         !kbase_kmod_align_size(1, page_size, NULL));

   puts("Kbase checked page-alignment tests passed");
   return 0;
}
