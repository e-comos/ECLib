#ifndef ECLIB_ATA_PROTOCOL_H
#define ECLIB_ATA_PROTOCOL_H

#include <stdint.h>

/* INFO has no request payload. Its reply data is ata_info_reply_t.
 * The request sequence is copied to each reply. */
#define ATA_MSG_SERVICE_READY    4u
#define ATA_MSG_SERVICE_FAILED   5u
#define ATA_MSG_INFO            0x4104u
#define ATA_MSG_INFO_REPLY      0x4105u
#define ATA_MSG_READ             0x4101u
#define ATA_MSG_WRITE            0x4102u
#define ATA_MSG_REPLY            0x4103u

#define ATA_SERVICE_ID           6u
#define ATA_SECTOR_SIZE          512u
#define ATA_MAX_SECTORS          7u
#define ATA_LBA28_MAX            0x0FFFFFFFu
#define ATA_LBA28_SECTOR_COUNT   0x10000000u
#define ATA_REPLY_HEADER_SIZE    ((uint32_t)sizeof(int32_t))
#define ATA_REQUEST_HEADER_SIZE  ((uint32_t)sizeof(uint32_t) * 2u)
#define ATA_INFO_REPLY_SIZE      ((uint32_t)sizeof(int32_t) + \
                                  (uint32_t)sizeof(uint32_t))

#define ATA_RESULT_OK       0
#define ATA_ERR_INVALID    (-22)
#define ATA_ERR_NO_SPACE   (-28)
#define ATA_ERR_IO         (-5)
#define ATA_ERR_TIMEOUT    (-110)
#define ATA_ERR_NO_DEVICE  (-19)

typedef struct ata_request {
	uint32_t lba;
	uint32_t count;
} __attribute__((packed)) ata_request_t;

typedef struct ata_reply {
	int32_t result;
} __attribute__((packed)) ata_reply_t;

typedef struct ata_info_reply {
	int32_t result;
	uint32_t sector_count;
} __attribute__((packed)) ata_info_reply_t;

static inline int ata_validate_range(uint32_t lba, uint32_t count)
{
	uint64_t last;

	if (count == 0 || count > ATA_MAX_SECTORS)
		return ATA_ERR_INVALID;
	if (lba > ATA_LBA28_MAX)
		return ATA_ERR_INVALID;

	last = (uint64_t)lba + (uint64_t)count - 1u;
	if (last > ATA_LBA28_MAX)
		return ATA_ERR_NO_SPACE;
	return ATA_RESULT_OK;
}

static inline int ata_validate_capacity(uint32_t lba, uint32_t count,
                                        uint32_t sector_count)
{
	int result = ata_validate_range(lba, count);
	uint64_t end;

	if (result != ATA_RESULT_OK)
		return result;
	if (sector_count == 0)
		return ATA_ERR_NO_DEVICE;

	end = (uint64_t)lba + count;
	if (end > sector_count)
		return ATA_ERR_NO_SPACE;
	return ATA_RESULT_OK;
}

static inline uint32_t ata_read_payload_size(uint32_t count)
{
	if (count == 0 || count > ATA_MAX_SECTORS)
		return 0;
	return ATA_REPLY_HEADER_SIZE + count * ATA_SECTOR_SIZE;
}

static inline uint32_t ata_write_payload_size(uint32_t count)
{
	if (count == 0 || count > ATA_MAX_SECTORS)
		return 0;
	return ATA_REQUEST_HEADER_SIZE + count * ATA_SECTOR_SIZE;
}

#endif
