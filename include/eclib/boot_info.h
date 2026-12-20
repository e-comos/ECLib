#ifndef ECLIB_BOOT_INFO_H
#define ECLIB_BOOT_INFO_H

#include <stdint.h>

typedef struct __attribute__((packed)) {
	uint64_t ebts_src;
	uint64_t ebts_size;
	uint64_t vga_src;
	uint64_t vga_size;
	uint64_t kbd_src;
	uint64_t kbd_size;
	uint64_t ata_src;
	uint64_t ata_size;
	uint64_t fs_src;
	uint64_t fs_size;
	uint64_t syscontrol_src;
	uint64_t syscontrol_size;
	uint32_t flags;
	uint32_t reserved;
} ecomos_boot_info_t;

#define ECOMOS_BOOT_INFO_ADDR 0x600000ULL
#define ECOMOS_INIT_STACK_BASE 0x610000ULL
#define ECOMOS_INIT_STACK_TOP 0x618000ULL
#define ECOMOS_EBTS_STACK_BASE 0x620000ULL
#define ECOMOS_EBTS_STACK_TOP 0x628000ULL

#define ECOMOS_VGA_BASE 0x700000ULL
#define ECOMOS_VGA_STACK_BASE 0x7F0000ULL
#define ECOMOS_VGA_STACK_TOP 0x800000ULL
#define ECOMOS_KBD_BASE 0x800000ULL
#define ECOMOS_KBD_STACK_BASE 0x8F0000ULL
#define ECOMOS_KBD_STACK_TOP 0x900000ULL
#define ECOMOS_ATA_BASE 0x900000ULL
#define ECOMOS_ATA_STACK_BASE 0x9F0000ULL
#define ECOMOS_ATA_STACK_TOP 0xA00000ULL
#define ECOMOS_FS_BASE 0xA00000ULL
#define ECOMOS_FS_STACK_BASE 0xAF0000ULL
#define ECOMOS_FS_STACK_TOP 0xB00000ULL
#define ECOMOS_SERVICE_SOURCE_WINDOW 0xBFF000ULL
#define ECOMOS_SERVICE_IMAGE_MAX 0xF0000ULL
#define ECOMOS_SERVICE_STACK_SIZE 0x10000ULL

#endif
