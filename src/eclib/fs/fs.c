/*
 * ECLib - E-comOS C Library
 * SLFD v10.3 - Extended File System Operations
 */
#include <slfd.h>
#include <eclib/fs_protocol.h>
#include "../io/fs_client.h"
#include <string.h>

static int copy_path(char dst[256], const char* path) {
	size_t len = strlen(path);
	if (len >= 256)
		return SLFD_ERR(ENAMETOOLONG);
	memcpy(dst, path, len + 1);
	return 0;
}

int stat(const char* path, struct stat* buf) {
	if (!path || !buf)
		return SLFD_ERR(EINVAL);
	fs_path_request_t request = {0};
	if (copy_path(request.path, path) < 0)
		return -errno;
	uint32_t received = 0;
	int64_t result = fs_client_call(FS_CMD_STAT, &request, sizeof(request),
	                                buf, sizeof(*buf), &received);
	if (result < 0)
		return (int)result;
	if (received != sizeof(*buf))
		return SLFD_ERR(EIO);
	return (int)result;
}

int mkdir(const char* path, uint32_t attr_mask) {
	if (!path)
		return SLFD_ERR(EINVAL);
	fs_path_value_request_t request = {0};
	if (copy_path(request.path, path) < 0)
		return -errno;
	request.value = attr_mask;
	return (int)fs_client_call(FS_CMD_MKDIR, &request, sizeof(request),
	                           0, 0, 0);
}

int rmdir(const char* path) {
	if (!path)
		return SLFD_ERR(EINVAL);
	fs_path_request_t request = {0};
	if (copy_path(request.path, path) < 0)
		return -errno;
	return (int)fs_client_call(FS_CMD_RMDIR, &request, sizeof(request),
	                           0, 0, 0);
}

int fs_opendir(const char* path) {
	if (!path)
		return SLFD_ERR(EINVAL);
	fs_path_request_t request = {0};
	if (copy_path(request.path, path) < 0)
		return -errno;
	return (int)fs_client_call(FS_CMD_OPENDIR, &request, sizeof(request),
	                           0, 0, 0);
}

int fs_readdir(fid_t dir, struct fs_dirent* ent) {
	if (!ent)
		return SLFD_ERR(EINVAL);
	int32_t request = dir;
	uint32_t received = 0;
	int64_t result = fs_client_call(FS_CMD_READDIR, &request, sizeof(request),
	                                ent, sizeof(*ent), &received);
	if (result < 0)
		return (int)result;
	if (result == 0)
		return 0;
	if (result != 1 || received != sizeof(*ent))
		return SLFD_ERR(EIO);
	return 1;
}

int fs_closedir(fid_t dir) {
	int32_t request = dir;
	return (int)fs_client_call(FS_CMD_CLOSEDIR, &request, sizeof(request),
	                           0, 0, 0);
}

int fs_unlink(const char* path) {
	if (!path)
		return SLFD_ERR(EINVAL);
	char request[256] = {0};
	if (copy_path(request, path) < 0)
		return -errno;
	return (int)fs_client_call(FS_CMD_UNLINK, request, sizeof(request),
	                           0, 0, 0);
}

int fs_rename(const char* oldpath, const char* newpath) {
	if (!oldpath || !newpath)
		return SLFD_ERR(EINVAL);
	fs_path_pair_request_t request = {0};
	if (copy_path(request.oldpath, oldpath) < 0 ||
	    copy_path(request.newpath, newpath) < 0)
		return -errno;
	return (int)fs_client_call(FS_CMD_RENAME, &request, sizeof(request),
	                           0, 0, 0);
}

int chmod(const char* path, uint32_t attr_mask) {
	if (!path)
		return SLFD_ERR(EINVAL);
	fs_path_value_request_t request = {0};
	if (copy_path(request.path, path) < 0)
		return -errno;
	request.value = attr_mask;
	return (int)fs_client_call(FS_CMD_CHMOD, &request, sizeof(request),
	                           0, 0, 0);
}

int chown(const char* path, uint32_t creator_level) {
	if (!path)
		return SLFD_ERR(EINVAL);
	fs_path_value_request_t request = {0};
	if (copy_path(request.path, path) < 0)
		return -errno;
	request.value = creator_level;
	return (int)fs_client_call(FS_CMD_CHOWN, &request, sizeof(request),
	                           0, 0, 0);
}

int symlink(const char* target, const char* linkpath) {
	if (!target || !linkpath)
		return SLFD_ERR(EINVAL);
	fs_symlink_request_t request = {0};
	if (copy_path(request.target, target) < 0 ||
	    copy_path(request.linkpath, linkpath) < 0)
		return -errno;
	return (int)fs_client_call(FS_CMD_SYMLINK, &request, sizeof(request),
	                           0, 0, 0);
}

ssize_t readlink(const char* path, char* buf, size_t bufsiz) {
	if (!path || !buf)
		return SLFD_ERR(EINVAL);
	if (bufsiz == 0)
		return SLFD_ERR(ERANGE);
	fs_readlink_request_t request = {0};
	if (copy_path(request.path, path) < 0)
		return -errno;
	request.capacity = bufsiz;

	uint32_t received = 0;
	int64_t result = fs_client_call(FS_CMD_READLINK, &request, sizeof(request),
	                                buf, bufsiz > UINT32_MAX ? UINT32_MAX : (uint32_t)bufsiz, &received);
	if (result == SLFD_ERR(EMSGSIZE))
		return SLFD_ERR(ERANGE);
	if (result < 0)
		return (ssize_t)result;
	if (received == 0 || buf[received - 1] != '\0')
		return SLFD_ERR(EIO);
	if ((size_t)result >= received)
		return SLFD_ERR(EIO);
	return (ssize_t)result;
}
