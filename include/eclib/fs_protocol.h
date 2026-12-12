#ifndef ECLIB_FS_PROTOCOL_H
#define ECLIB_FS_PROTOCOL_H

#include <stdint.h>

#define FS_CMD_OPEN     0x3001u
#define FS_CMD_CLOSE    0x3002u
#define FS_CMD_READ     0x3003u
#define FS_CMD_WRITE    0x3004u
#define FS_CMD_SEEK     0x3005u
#define FS_CMD_PIPE     0x3006u
#define FS_CMD_GODIR    0x3007u
#define FS_CMD_GODIRF   0x3008u
#define FS_CMD_GETWD    0x3009u
#define FS_CMD_CPFID    0x300Au
#define FS_CMD_CPFID2   0x300Bu
#define FS_CMD_SETFLAGS 0x300Cu
#define FS_CMD_UMASK    0x300Du
#define FS_CMD_STAT     0x3010u
#define FS_CMD_MKDIR    0x3011u
#define FS_CMD_RMDIR    0x3012u
#define FS_CMD_OPENDIR  0x3013u
#define FS_CMD_READDIR  0x3014u
#define FS_CMD_CLOSEDIR 0x3015u
#define FS_CMD_UNLINK   0x3016u
#define FS_CMD_RENAME   0x3017u
#define FS_CMD_CHMOD    0x3018u
#define FS_CMD_CHOWN    0x3019u
#define FS_CMD_SYMLINK  0x301Au
#define FS_CMD_READLINK 0x301Bu
#define MSG_FS_REPLY    0x30FFu

typedef struct {
	int64_t result;
	uint32_t payload_size;
	uint32_t reserved;
} fs_reply_header_t;

typedef struct {
	char type[4];
	char mode[4];
	char addr[256];
} fs_open_request_t;

typedef struct {
	char type[4];
	int32_t fid;
} fs_file_request_t;

typedef struct {
	char type[4];
	int32_t fid;
	uint64_t count;
} fs_io_request_t;

typedef struct {
	char type[4];
	int32_t fid;
	int64_t offset;
	int32_t whence;
} fs_seek_request_t;

typedef struct {
	uint64_t capacity;
} fs_capacity_request_t;

typedef struct {
	char path[256];
} fs_path_request_t;

typedef struct {
	char path[256];
	uint32_t value;
} fs_path_value_request_t;

typedef struct {
	char oldpath[256];
	char newpath[256];
} fs_path_pair_request_t;

typedef struct {
	char target[256];
	char linkpath[256];
} fs_symlink_request_t;

typedef struct {
	int32_t first;
	int32_t second;
} fs_fd_pair_request_t;

typedef struct {
	char path[256];
	uint64_t capacity;
} fs_readlink_request_t;

#endif
