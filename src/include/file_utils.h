#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdint.h>
#include "types.h"

struct FILE_t
{
	char fn[12]; //Filename
	char access_mode[3]; //Access_mode
	uint32_t starting_cluster;
	size_t size;
	uint8_t in_memory;
	uint8_t *starting_addr;
	uint8_t *current_point; //If in memory this points to the memory with the data
				//It also will increment when a read is called
};

struct FILE_t *fopen(const char file_name[], const char access_mode[], struct FILE_t *file);
size_t fread(void *dst, size_t size, size_t num_members, struct FILE_t *file);

#endif
