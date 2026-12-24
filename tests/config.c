#include "config.h"
#include <assert.h>
#include <stdio.h>
static void check(const wchar_t *file,const wchar_t *value,int key,unsigned mods) {
    Config c;
    config_set_defaults(&c);
    assert(WritePrivateProfileStringW(L"tactical_pause",L"pause_key",value,file));
    assert(config_load(&c,file));
    assert(c.valid && c.target_fps==90 && c.pause_key==key && c.pause_mods==mods);
}
int main(void) {
    wchar_t dir[MAX_PATH],file[MAX_PATH];
    assert(GetTempPathW(MAX_PATH,dir));
    assert(GetTempFileNameW(dir,L"twp",0,file));
    check(file,L"SPACE",VK_SPACE,0);
    check(file,NULL,VK_SPACE,0);
    check(file,L"p",'P',0);
    check(file,L"F6",VK_F6,0);
    check(file,L"tab",VK_TAB,0);
    check(file,L"BACKSPACE",VK_BACK,0);
    check(file,L"ctrl + Space",VK_SPACE,MOD_CONTROL);
    check(file,L"shift+alt+F24",VK_F24,MOD_SHIFT|MOD_ALT);
    check(file,L"F25",VK_SPACE,0);
    check(file,L"CTRL++P",VK_SPACE,0);
    check(file,L"CTRL+CTRL+P",VK_SPACE,0);
    check(file,L"",VK_SPACE,0);
    DeleteFileW(file);
    puts("INI tests passed");
}
