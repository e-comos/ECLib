/*
 * ECLib - E-comOS C Library
 * SLFD v10.2 - File and Device I/O
 */
#include <slfd.h>
#include <eclib/fs_protocol.h>
#include "fs_client.h"
#include <string.h>

static int copy_field(char* dst, size_t dst_size, const char* src) {
	size_t len = strlen(src);
	if (len >= dst_size)
		return SLFD_ERR(ENAMETOOLONG);
	memcpy(dst, src, len + 1);
	return 0;
}

fid_t open(const char* type, const char* mode, const char* addr) {
	if (!type || !mode || !addr)
		return SLFD_ERR(EINVAL);

	fs_open_request_t request = {0};
	if (copy_field(request.type, sizeof(request.type), type) < 0 ||
	    copy_field(request.mode, sizeof(request.mode), mode) < 0 ||
	    copy_field(request.addr, sizeof(request.addr), addr) < 0)
		return -errno;

	int64_t result = fs_client_call(FS_CMD_OPEN, &request, sizeof(request),
	                                0, 0, 0);
	return (fid_t)result;
}

int close(const char* type, fid_t fid) {
	if (!type)
		return SLFD_ERR(EINVAL);
	fs_file_request_t request = {.fid = fid};
	if (copy_field(request.type, sizeof(request.type), type) < 0)
		return -errno;
	return (int)fs_client_call(FS_CMD_CLOSE, &request, sizeof(request),
	                           0, 0, 0);
}

ssize_t read(const char* type, fid_t fid, void* buf, size_t count) {
	if (!type || (count != 0 && !buf))
		return SLFD_ERR(EINVAL);
	if (count == 0)
		return 0;

	size_t total = 0;
	const size_t max_chunk = IPC_MAX_DATA_SIZE - sizeof(fs_reply_header_t);
	while (total < count) {
		size_t chunk = count - total;
		if (chunk > max_chunk)
			chunk = max_chunk;

		fs_io_request_t request = {.fid = fid, .count = chunk};
		if (copy_field(request.type, sizeof(request.type), type) < 0)
			return total ? (ssize_t)total : -errno;
		uint32_t received = 0;
		int64_t result = fs_client_call(FS_CMD_READ, &request, sizeof(request),
		                                (uint8_t*)buf + total,
		                                (uint32_t)chunk, &received);
		if (result < 0)
			return total ? (ssize_t)total : (ssize_t)result;
		if ((uint64_t)result > chunk || received != (uint32_t)result)
			return total ? (ssize_t)total : SLFD_ERR(EIO);
		total += (size_t)result;
		if ((size_t)result < chunk)
			break;
	}
	return (ssize_t)total;
}

ssize_t write(const char* type, fid_t fid, const void* buf, size_t count) {
	if (!type || (count != 0 && !buf))
		return SLFD_ERR(EINVAL);
	if (count == 0)
		return 0;

	const size_t request_header_size = sizeof(fs_io_request_t);
	const size_t max_chunk = IPC_MAX_DATA_SIZE - request_header_size;
	size_t total = 0;
	while (total < count) {
		size_t chunk = count - total;
		if (chunk > max_chunk)
			chunk = max_chunk;
		union {
			uint64_t alignment;
			uint8_t bytes[IPC_MAX_DATA_SIZE];
		} request_buffer;

		uint8_t* request_data = request_buffer.bytes;
		fs_io_request_t* request = (fs_io_request_t*)request_data;
		memset(request, 0, request_header_size);
		request->fid = fid;
		request->count = chunk;
		if (copy_field(request->type, sizeof(request->type), type) < 0) {
			return total ? (ssize_t)total : -errno;
		}
		memcpy(request_data + request_header_size,
		       (const uint8_t*)buf + total, chunk);
		int64_t result = fs_client_call(FS_CMD_WRITE, request_data,
		                                (uint32_t)(request_header_size + chunk),
		                                0, 0, 0);
		if (result < 0)
			return total ? (ssize_t)total : (ssize_t)result;
		if ((uint64_t)result > chunk)
			return total ? (ssize_t)total : SLFD_ERR(EIO);
		total += (size_t)result;
		if ((size_t)result < chunk)
			break;
	}
	return (ssize_t)total;
}

off_t io_seek(const char* type, fid_t fid, off_t offset, int whence) {
	if (!type)
		return SLFD_ERR(EINVAL);
	fs_seek_request_t request = {
	    .fid = fid, .offset = offset, .whence = whence};
	if (copy_field(request.type, sizeof(request.type), type) < 0)
		return -errno;
	return (off_t)fs_client_call(FS_CMD_SEEK, &request, sizeof(request),
	                             0, 0, 0);
}

fid_t pipe(pid_t to_who) {
	int32_t target = to_who;
	return (fid_t)fs_client_call(FS_CMD_PIPE, &target, sizeof(target), 0, 0, 0);
}

int godir(const char* path) {
	if (!path)
		return SLFD_ERR(EINVAL);
	char request[256] = {0};
	if (copy_field(request, sizeof(request), path) < 0)
		return -errno;
	return (int)fs_client_call(FS_CMD_GODIR, request, sizeof(request), 0, 0, 0);
}

int godir_byfid(fid_t fid) {
	int32_t request = fid;
	return (int)fs_client_call(FS_CMD_GODIRF, &request, sizeof(request),
	                           0, 0, 0);
}

int getwd(char* buf, size_t size) {
	if (!buf || size == 0)
		return SLFD_ERR(EINVAL);
	fs_capacity_request_t request = {
	    .capacity = size > UINT32_MAX ? UINT32_MAX : (uint64_t)size};
	uint32_t received = 0;
	int64_t result = fs_client_call(FS_CMD_GETWD, &request, sizeof(request), buf,
	                                size > UINT32_MAX ? UINT32_MAX : (uint32_t)size,
	                                &received);
	if (result < 0)
		return (int)result;
	if (received == 0 || buf[received - 1] != '\0')
		return SLFD_ERR(EIO);
	return 0;
}

fid_t cpfid(fid_t fid) {
	int32_t request = fid;
	return (fid_t)fs_client_call(FS_CMD_CPFID, &request, sizeof(request),
	                             0, 0, 0);
}

int cpfid2(fid_t oldfd, fid_t newfd) {
	fs_fd_pair_request_t request = {oldfd, newfd};
	return (int)fs_client_call(FS_CMD_CPFID2, &request, sizeof(request),
	                           0, 0, 0);
}

int set_flags(fid_t fid, int flags) {
	int32_t request[2] = {fid, flags};
	return (int)fs_client_call(FS_CMD_SETFLAGS, request, sizeof(request),
	                           0, 0, 0);
}

int umask(int mask) {
	int32_t request = mask;
	return (int)fs_client_call(FS_CMD_UMASK, &request, sizeof(request),
	                           0, 0, 0);
}
