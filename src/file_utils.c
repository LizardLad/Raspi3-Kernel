#include <stdint.h>

#include "include/printf.h"
#include "include/fat.h"
#include "include/file_utils.h"
#include "include/types.h"
#include "include/uart.h"
#include "include/sd.h"

#define strncpy __builtin_strncpy
#define strncmp __builtin_strncmp
#define memcpy __builtin_memcpy
#define strlen __builtin_strlen


struct FILE_t *fopen(const char file_name[12], const char access_mode[3], struct FILE_t *file) //With SFN there is a max length thankfully
{
	char *accepted_access_mode = "rb";
	/*if(!strncmp(access_mode, accepted_access_mode, 2))
	{
		printf("[ERROR] Access mode error\n");
		printf("Provided access mode: %s Accepted access mode: %s\n", access_mode, accepted_access_mode);
		return NULL;
	}*/
	
	strncpy(file->fn, file_name, strlen(file_name));
	strncpy(file->access_mode, access_mode, strlen(access_mode));
	file->in_memory = 1;
	file->starting_cluster = fat_getcluster((char *)file_name);
	if(!file->starting_cluster) 
	{
		printf("Couldn't get size!\n");
		return NULL;
	}
	file->current_point = (uint8_t *)fat_readfile(file->starting_cluster);
	file->starting_addr = file->current_point;

	////////////////////////////////////This will get the size of the file
	bpb_t *bpb=(bpb_t*)&_end;
	fatdir_t *dir=(fatdir_t*)&_end;
	unsigned int root_sec, s;
	// find the root directory's LBA
	root_sec=((bpb->spf16?bpb->spf16:bpb->spf32)*bpb->nf)+bpb->rsc;
	s = (bpb->nr0 + (bpb->nr1 << 8));
	uart_puts("FAT number of root diretory entries: ");
	uart_hex(s);
	s *= sizeof(fatdir_t);
	if(bpb->spf16==0)
	{
		// adjust for FAT32
		root_sec+=(bpb->rc-2)*bpb->spc;
	}
	// add partition LBA
	root_sec+=partitionlba;
	uart_puts("\nFAT root directory LBA: ");
	uart_hex(root_sec);
	uart_puts("\n");
	// load the root directory
	if(sd_readblock(root_sec,(unsigned char*)&_end,s/512+1))
	{
		// iterate on each entry and print out
		for(;dir->name[0]!=0;dir++)
		{
			// is it a valid entry?
			if(dir->name[0]==0xE5 || dir->attr[0]==0xF) continue;
 			if(memcmp(dir->name, file_name, 11)) continue;
			printf("Size of file: %d\n", dir->size);
			file->size = dir->size;
			return file;
		}
	}
	else
	{
		uart_puts("ERROR: Unable to load root directory\n");
	}
	return NULL;
}

size_t fread(void *dst, size_t size, size_t num_members, struct FILE_t *file)
{
	//Weird implementation returns num of bytes in all cases
	if(!size || !num_members) return 0;
	if(size * num_members > (file->starting_addr + file->size - file->current_point)) return 0;//Get current size until EOF
	memcpy(dst, (const void *)file->current_point, size * num_members);
	file->current_point += size * num_members;
	return size * num_members;
}
