#include "game_layout.h"
#include "pause_layout.h"
#include "log.h"
#include <assert.h>
#include <stdio.h>
static int key;
#define GetAsyncKeyState(k) ((k)==VK_SPACE ? key : 0)
#define GetWindowThreadProcessId(w,p) (*(p)=1)
#define GetCurrentProcessId() 1
#define log_line(x) puts(x)
#include "game_patches.c"
static u8 image[0x1800000],obj[0x20000];
int wmain(int argc,wchar_t **argv){
 assert(argc==2);
 HANDLE file=CreateFileW(argv[1],GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
 HANDLE map=CreateFileMappingW(file,NULL,PAGE_READONLY|SEC_IMAGE_NO_EXECUTE,0,0,NULL);
 u8 *base=MapViewOfFile(map,FILE_MAP_READ,0,0,0);
 assert(base);
 IMAGE_NT_HEADERS32 *nt=(void*)(base+((IMAGE_DOS_HEADER*)base)->e_lfanew);
 GameLayout game={0};
 game.module=base;
 game.pe_size_of_image=nt->OptionalHeader.SizeOfImage;
 game.pe_timestamp=nt->FileHeader.TimeDateStamp;
 resolve_pause_layout(&game);
 assert(game.pause_root_rva);
 game.module=image;g_game=&game;
 Config cfg={0};cfg.pause_key=VK_SPACE;g_config=&cfg;
 *(u8**)(image+game.pause_root_rva)=obj;
 u8 *flag=obj+game.pause_flag_offset;
 flag[5]=1;tactical_start();
 key=-1;tactical_input();assert(*flag==1 && pause_owner==obj);
 tactical_input();assert(*flag==1);
 key=0;tactical_input();key=-1;tactical_input();assert(!*flag && !pause_owner);
 game.pause_root_rva=0;key=0;tactical_input();key=-1;tactical_input();assert(!*flag);
 puts("PASS");
}
