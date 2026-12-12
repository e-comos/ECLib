#ifndef ECLIB_SERVICE_PROTOCOL_H
#define ECLIB_SERVICE_PROTOCOL_H

#include <stdint.h>

#define MSG_SERVICE_REGISTER 1u
#define MSG_SERVICE_LOOKUP 2u
#define MSG_SERVICE_START 3u
#define MSG_SERVICE_READY 4u
#define MSG_SERVICE_FAILED 5u

#define MSG_AUTH_QUERY 0x2100u
#define MSG_AUTH_REPLY 0x2101u
#define MSG_AUTH_SET_LEVEL 0x2102u
#define MSG_AUTH_SET_REPLY 0x2103u

typedef struct {
	uint32_t service_id;
} service_lookup_request_t;

typedef struct {
	int32_t result;
	uint32_t thread_id;
} service_lookup_reply_t;

typedef struct {
	uint32_t thread_id;
} ula_query_request_t;

typedef struct {
	int32_t result;
	uint32_t level;
	uint32_t io_flags;
	uint32_t service_id;
} ula_query_reply_t;

typedef struct {
	uint32_t level;
} ula_set_level_request_t;

#endif
