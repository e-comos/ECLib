#ifndef ECLIB_FS_CLIENT_H
#define ECLIB_FS_CLIENT_H

#include <stdint.h>

int64_t fs_client_call(uint32_t command, const void* request,
                       uint32_t request_size, void* response,
                       uint32_t response_capacity,
                       uint32_t* response_size);

#endif
