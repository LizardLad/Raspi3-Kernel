#include <stdint.h>
#include <math.h>
#include <string.h>
#include "include/GLES.h"
#include "include/uart.h"
#include "include/lfb.h"
#include "include/malloc.h"
#include "include/console.h"
#include "include/sound.h"	//init_audio_jack(), play_audio...
#include "include/system.h"	//clocks_init();
#include "include/mmu.h"
#include "include/printf.h"
#include "include/multicore.h"
#include "include/gpu_memory.h"
#include "include/start.h"
#include "include/delays.h"
#include "include/scene.h"
#include "include/interupts.h"
#include "include/debug.h"
#include "include/fat.h"
#include "include/sd.h"
#include "include/file_utils.h"
#include "include/load.h"
#include "include/mbox_calls.h"
#include "include/edid.h"

INCLUDE_BINARY_FILE(voxel_world, "world.bin", ".rodata.world");

//static uint32_t shader[18] = {  	// Vertex Color Shader
//		0x958e0dbf, 0xd1724823,	/* mov r0, vary; mov r3.8d, 1.0 */
//		0x818e7176, 0x40024821,	/* fadd r0, r0, r5; mov r1, vary */
//		0x818e7376, 0x10024862,	/* fadd r1, r1, r5; mov r2, vary */
//		0x819e7540, 0x114248a3,	/* fadd r2, r2, r5; mov r3.8a, r0 */
//		0x809e7009, 0x115049e3,	/* nop; mov r3.8b, r1 */
//		0x809e7012, 0x116049e3,	/* nop; mov r3.8c, r2 */
//		0x159e76c0, 0x30020ba7,	/* mov tlbc, r3; nop; thrend */
//		0x009e7000, 0x100009e7,	/* nop; nop; nop */
//		0x009e7000, 0x500009e7,	/* nop; nop; sbdone */
//};

//RENDER_STRUCT scene = { 0 };

/*struct VC4_Vertex {
	uint16_t  X;				// X in 12.4 fixed point
	uint16_t  Y;				// Y in 12.4 fixed point
	uint32_t  Z;				// Z in 4 byte float format
	uint32_t  W;				// 1/W in byte float format
	uint32_t  VRed;				// Varying 0 (Red)
	uint32_t  VGreen;			// Varying 1 (Green)
	uint32_t  VBlue;			// Varying 2 (Blue)
} __packed;
*/

void core_print(void *data)
{
	printf("[CORE %d] [INFO] %s\n", get_core_id(), (char *)(uintptr_t)data);
}

void main()
{
	printf_init(console_print);
	//printf_init(uart_puts);
	
	//Setup clocks first due to firmware bug
	clocks_init(); //Just reclocks the CPU
	//Eventually this function will save the clocks of everything and set them
	//after setting the CPU just so the CPU doesn't mess with everything.

	//Setup videocore
	//init_V3D();
	
	// set up serial console
	uart_init();
	//Setup framebuffer
	lfb_init();
	
	//dynamic_memory_alloc_init();
	console_init();	
	init_audio_jack();

	//fat_init();
	//fileio_test();

	//gl_quad_scene_init(&scene, &(shader[0]));

	//Create mmu table on Core 0
	init_page_table();
	mmu_init(); //Now turn on MMU on Core 0

	//multicore_init(); //Now core_execute is avalible to be run after this

	//char *core_print_data = "Hello World";
	//core_execute(1, 1, &core_print, (void *)core_print_data, NULL);
	//core_execute(2, 2, &play_audio, (void *)&believer_start, (void *)&believer_end);

	printf("[INFO] Core 0 made it this far\n");
	
	
	
	
	
	struct FILE_t real_file;	
	struct FILE_t *file = &real_file;
	strncpy(file->fn, "WORLD   BIN", 11);	
	strncpy(file->access_mode, "rb", 2);
	file->in_memory = 1;
	file->starting_cluster = 0;
	file->current_point = (uint8_t *)&voxel_world_start;
	file->size = (uint8_t *)&voxel_world_end - file->current_point;
	char test[512];
	printf("File size %d\n", file->size);
	int32_t SCX, SCY, SCZ, CX, CY, CZ;
	get_world_dimentions_from_file(&SCX, &SCY, &SCZ, &CX, &CY, &CZ, file);
	file->current_point = (uint8_t *)&voxel_world_start;
	load_world(SCX, SCY, SCZ, CX, CY, CZ, file);	
	
	
	
	
	
	
	
	
	
	
	
	
	/*uint32_t cluster = 0;
	//if(sd_init()==SD_OK)
	//{
		// read the master boot record and find our partition
		if(fat_getpartition())
		{

			fat_listdirectory();

			struct FILE_t file_real;
			struct FILE_t *file = &file_real;
			//file = fopen("LICENC~1BRO", "rb", file);
			//if(!file)
			//{
			//	printf("[ERROR] Couldn't open file!\n");
			//
			//else
			//{
			//	//Let's print the licence or at least the first 512 chars
			//	char test[512];
			//	printf("file_info %d\n", (file->size));
			//	printf("read %d bytes!\n", fread(test, 512, 1, file));
			//	printf("%s\n", test);
			//}
			

			//// find out file in root directory entries
			//fat_listdirectory();
			//cluster=fat_getcluster("LICENC~1BRO");
			//if(cluster==0)
			//{
			//	printf("Using the Kernel\n");
			//	cluster=fat_getcluster("KERNEL8 IMG");
			//}
			//else{printf("Using the licence\n");}
			//if(cluster)
			//{
			//	// read into memory
			//	printf("%s\n", fat_readfile(cluster));
			//}

		}
		else
		{
			printf("FAT partition not found???\n");
		}
	}
	else
	{
		printf("SD BAD");
	}*/

	//struct edid_data data;
	//memset(&data, 0, 128);
	//get_edid(&data);
	//print_three_letter_code(&data);

	// echo everything back
	while(1) 
	{
		uart_send(uart_getc());
		printf(" ");
	}

	// Release resources
	//V3D_DestroyScene(&scene);	
}
