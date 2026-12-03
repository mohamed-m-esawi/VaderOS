#ifndef MM_PAGING_H
#define MM_PAGING_H

#define PAGE_SIZE     4096
#define PAGE_ENTRIES  1024
#define PAGE_PRESENT  0x1
#define PAGE_WRITABLE 0x2

/* Called from boot.s before paging is enabled; lives in low memory. */
void paging_init(void);

void paging_remove_identity_mapping(void);

#endif
