#include "fs_client.h"

#include <eclib/fs_protocol.h>
#include <eclib/service_protocol.h>
#include <slfd.h>
#include <string.h>

static uint32_t cached_fs_thread;
static uint32_t next_sequence;

static uint32_t allocate_sequence(void) {
	return __sync_add_and_fetch(&next_sequence, 1u);
}

static int lookup_service(uint32_t service_id, uint32_t* thread_id) {
	ipc_message_t message = {0};
	service_lookup_request_t lookup = {.service_id = service_id};
	uint32_t sequence = allocate_sequence();

	message.type = MSG_SERVICE_LOOKUP;
	message.target = INIT_SERVICE_THREAD_ID;
	message.sequence = sequence;
	message.size = sizeof(lookup);
	memcpy(message.data, &lookup, sizeof(lookup));
	if (sys_ipc_send(INIT_SERVICE_THREAD_ID, &message) != 0)
		return SLFD_ERR(EAGAIN);

	memset(&message, 0, sizeof(message));
	if (sys_ipc_receive(&message) != 0)
		return SLFD_ERR(EAGAIN);
	if (message.type != MSG_SERVICE_LOOKUP ||
	    message.source != INIT_SERVICE_THREAD_ID ||
	    message.sequence != sequence ||
	    message.size < sizeof(service_lookup_reply_t))
		return SLFD_ERR(EIO);

	service_lookup_reply_t result;
	memcpy(&result, message.data, sizeof(result));
	if (result.result < 0) {
		errno = (int)-result.result;
		return (int)result.result;
	}
	if (result.thread_id == 0)
		return SLFD_ERR(ENODEV);
	*thread_id = result.thread_id;
	return 0;
}

int64_t fs_client_call(uint32_t command, const void* request_data,
                       uint32_t request_size, void* response_data,
                       uint32_t response_capacity,
                       uint32_t* response_size) {
	if (request_size > IPC_MAX_DATA_SIZE ||
	    (request_size != 0 && request_data == 0) ||
	    (response_capacity != 0 && response_data == 0))
		return SLFD_ERR(EINVAL);

	if (response_size)
		*response_size = 0;

	for (int attempt = 0; attempt < 2; ++attempt) {
		ipc_message_t request = {0};
		ipc_message_t reply = {0};
		uint32_t sequence = allocate_sequence();
		int send_result;

		if (cached_fs_thread == 0) {
			int lookup_result =
			    lookup_service(SERVICE_FILE_SYSTEM, &cached_fs_thread);
			if (lookup_result < 0) {
				errno = -lookup_result;
				return lookup_result;
			}
		}

		request.type = command;
		request.target = cached_fs_thread;
		request.sequence = sequence;
		request.size = request_size;
		if (request_size)
			memcpy(request.data, request_data, request_size);

		send_result = sys_ipc_send(cached_fs_thread, &request);
		if (send_result != 0) {
			cached_fs_thread = 0;
			continue;
		}

		if (sys_ipc_receive(&reply) != 0)
			return SLFD_ERR(EAGAIN);
		if (reply.type != MSG_FS_REPLY ||
		    reply.source != cached_fs_thread ||
		    reply.sequence != sequence ||
		    reply.size < sizeof(fs_reply_header_t))
			return SLFD_ERR(EIO);

		fs_reply_header_t header;
		memcpy(&header, reply.data, sizeof(header));
		if (header.payload_size > reply.size - sizeof(header))
			return SLFD_ERR(EIO);
		if (header.payload_size > response_capacity)
			return SLFD_ERR(EMSGSIZE);
		if (header.payload_size && response_data)
			memcpy(response_data, reply.data + sizeof(header),
			       header.payload_size);
		if (response_size)
			*response_size = header.payload_size;
		int64_t result = header.result;
		if (result < 0)
			errno = (int)-result;
		return result;
	}

	return SLFD_ERR(EAGAIN);
}
