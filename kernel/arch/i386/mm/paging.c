#include <stdint.h>
#include <mm/paging.h>

/* Both tables live in low memory (.bss.bootstrap) so paging_init can fill
 * them before paging is on. page_directory stays global: boot.s loads it
 * into CR3 by name. */
uint32_t page_directory[PAGE_ENTRIES]
__attribute__((aligned(PAGE_SIZE), section(".bss.bootstrap")));

static uint32_t first_page_table[PAGE_ENTRIES]
__attribute__((aligned(PAGE_SIZE), section(".bss.bootstrap")));

__attribute__((section(".bootstrap.text")))
void paging_init(void) {
  for (uint32_t i = 0; i < PAGE_ENTRIES; i++) {
    page_directory[i] = 0;
    first_page_table[i] = (i * PAGE_SIZE) | PAGE_PRESENT | PAGE_WRITABLE;
  }

  page_directory[0] = (uint32_t)first_page_table | PAGE_PRESENT | PAGE_WRITABLE;

  // higher half mapping: virtual 0xC0000000 -> physical 0.
  page_directory[768] = (uint32_t)first_page_table | PAGE_PRESENT | PAGE_WRITABLE;
}

void paging_remove_identity_mapping(void) {
    page_directory[0] = 0;

    __asm__ volatile (
        "mov %0, %%cr3"
        :
        : "r" ((uint32_t)page_directory)
        : "memory"
    );
}
