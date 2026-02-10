#include "include/file_utils.h"
#include "include/printf.h"
#include <stdint.h>
//#include <string.h>
//#include <stdlib.h>
#include "include/fat.h"
#include "include/load.h"

/*int main()
{
	int32_t SCX, SCY, SCZ, CX, CY, CZ;
	get_world_dimentions_from_file(&SCX, &SCY, &SCZ, &CX, &CY, &CZ, "../../build/world.bin");
	load_world(SCX, SCY, SCZ, CX, CY, CZ);
	return 0;
}*/

int get_world_dimentions_from_file(int32_t *SCX, int32_t *SCY, int32_t *SCZ, int32_t *CX, int32_t *CY, int *CZ, struct FILE_t *file)
{
	struct FILE_t *voxel_world_save_file = file;
	if(!voxel_world_save_file)
	{
		printf("[ERROR] Unable to open file to read!\n[ERROR] Error occured trying to read world dimentions from file!\n");
		*SCX = 32;
		*SCY = 2;
		*SCZ = 32;
		*CX = 16;
		*CY = 32;
		*CZ = 16;
		return 1;
	}

	struct save_file_info_t voxel_world_info = { 0 };
	printf("Size of read %d\n", fread(&voxel_world_info, sizeof(struct save_file_info_t), 1, voxel_world_save_file));
	printf("name:%s", voxel_world_info.file_type);
	if(__builtin_strncmp(voxel_world_info.file_type, "VOXELWORLD", 10))
	{
		printf("[ERROR] Not a voxel world file\nname:%s", voxel_world_info.file_type);
		return 2;
	}
	if(voxel_world_info.file_type_version != FILE_VERSION)
	{
		printf("[ERROR] File version incorrect\n");
		return 3;
	}

	*SCX = voxel_world_info.superchunk_x_dimention;
	*SCY = voxel_world_info.superchunk_y_dimention;
	*SCZ = voxel_world_info.superchunk_z_dimention;
	*CX = voxel_world_info.chunk_x_dimention;
	*CY = voxel_world_info.chunk_y_dimention;
	*CZ = voxel_world_info.chunk_z_dimention;
	return 0;
}

int load_world(int32_t SCX, int32_t SCY, int32_t SCZ, int32_t CX, int32_t CY, int32_t CZ, struct FILE_t *file)
{
	struct FILE_t *voxel_world_save_file = file;
	if(!voxel_world_save_file)
	{
		printf("[ERROR] Unable to open file to read!\n[ERROR] Error occured trying to read world dimentions from file!\n");
		return 1;
	}

	//Still read the file info to check.
	//Just a safe guard
	struct save_file_info_t voxel_world_info = { 0 };
	fread(&voxel_world_info, sizeof(struct save_file_info_t), 1, voxel_world_save_file);
	if(__builtin_strncmp(voxel_world_info.file_type, "VOXELWORLD", 10))
	{
		printf("[ERROR] Not a voxel world file\n");
		return 2;
	}
	if(voxel_world_info.file_type_version != FILE_VERSION)
	{
		printf("[ERROR] File version incorrect\n");
		return 3;
	}

	if(voxel_world_info.superchunk_x_dimention != SCX || \
	voxel_world_info.superchunk_y_dimention != SCY || \
	voxel_world_info.superchunk_z_dimention != SCZ || \
	voxel_world_info.chunk_x_dimention != CX || \
	voxel_world_info.chunk_y_dimention != CY || \
	voxel_world_info.chunk_z_dimention != CZ) //File has changed since last read it must have been modified
	{
		printf("[ERROR] File changed since last read!\n[ERROR] Please restart the program!\n");
		return 4;
	}
	//The file now looks ok to work with
	struct chunk_save_data_t chunk_save_data = { 0 };
	for(int x = 0; x < SCX; x++)
	{
		for(int y = 0; y < SCY; y++)
		{
			for(int z = 0; z < SCZ; z++)
			{
				fread(&chunk_save_data, sizeof(struct chunk_save_data_t), 1, voxel_world_save_file);
				if(strncmp(chunk_save_data.name, "CHNK", 4))
				{
					//Not a chunk
					printf("[ERROR] Expected chunk encountered something else!\n[ERROR] Please check file integrity\n!");
					return 5;
				}
				chunk_print(x, y, z, voxel_world_save_file, CX, CY, CZ);
			}
		}
	}
	//fclose(voxel_world_save_file);
	printf("[INFO] Loaded!\n");
	return 0;
}
						
void chunk_print(int chunk_x, int chunk_y, int chunk_z, struct FILE_t *voxel_world_save_file, int32_t CX, int32_t CY, int32_t CZ)
{
	struct block_save_data_t block_save_data = { 0 };

	for(int x = 0; x < CX; x++)
	{
		for(int y = 0; y < CY; y++)
		{
			for(int z = 0; z < CZ; z++)
			{
				fread(&block_save_data, sizeof(struct block_save_data_t), 1, voxel_world_save_file);
				if(strncmp(block_save_data.name, "BLOCK", 5)) //Encountered data isn't a block
				{
					//Error
					printf("[ERROR] Data encountered isn't a block when expecting block!\n");
					//exit(1);
					return;
				}
				if(block_save_data.type != 0)
				{
					printf("[INFO] New block at X:%3d Y:%3d Z:%3d | In chunk X:%3d Y:%3d Z%3d\n", x, y, z, chunk_x, chunk_y, chunk_z);
				}
			}
		}
	}
}

