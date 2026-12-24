#include "config.h"
#include <wchar.h>

static int key_code(const wchar_t *key) {
    static const struct { const wchar_t *name; int code; } names[] = {
        {L"SPACE",VK_SPACE},{L"TAB",VK_TAB},{L"BACKSPACE",VK_BACK},
        {L"ENTER",VK_RETURN},{L"PAUSE",VK_PAUSE},{L"INSERT",VK_INSERT},
        {L"DELETE",VK_DELETE},{L"HOME",VK_HOME},{L"END",VK_END},
        {L"PAGEUP",VK_PRIOR},{L"PAGEDOWN",VK_NEXT}
    };
    if (!*key) return 0;
    if (!key[1] && ((*key >= 'A' && *key <= 'Z') || (*key >= '0' && *key <= '9')))
        return *key;
    if (*key == 'F' && key[1] >= '1' && key[1] <= '9' && wcslen(key)<=3) {
        int n = key[1]-'0';
        if (key[2] >= '0' && key[2] <= '9') n = n*10 + key[2]-'0';
        else if (key[2]) return 0;
        return n<=24 ? VK_F1+n-1 : 0;
    }
    for (unsigned i=0; i<ARRAY_COUNT(names); ++i)
        if (!wcscmp(key,names[i].name)) return names[i].code;
    return 0;
}

static void load_pause_key(Config *config, const wchar_t *path) {
    wchar_t buf[80];
    config->pause_key=VK_SPACE;
    config->pause_mods=0;
    DWORD size=GetPrivateProfileStringW(L"tactical_pause",L"pause_key",L"SPACE",
                                        buf,ARRAY_COUNT(buf),path);
    if (size>=ARRAY_COUNT(buf)-1) return;
    unsigned mods=0;
    wchar_t *part=buf;
    for (;;) {
        wchar_t *next=wcschr(part,L'+');
        if (next) *next=0;
        part+=wcsspn(part,L" \t");
        size_t len=wcslen(part);
        while (len && (part[len-1]==' ' || part[len-1]=='\t')) part[--len]=0;
        for (size_t i=0;i<len;++i)
            if (part[i]>='a' && part[i]<='z') part[i]-='a'-'A';
        if (!next) break;
        unsigned bit=!wcscmp(part,L"CTRL") ? MOD_CONTROL :
                     !wcscmp(part,L"SHIFT") ? MOD_SHIFT :
                     !wcscmp(part,L"ALT") ? MOD_ALT : 0;
        if (!bit || (mods & bit)) return;
        mods |= bit;
        part=next+1;
    }
    int key=key_code(part);
    if (key) {
        config->pause_key=key;
        config->pause_mods=mods;
    }
}


void config_set_defaults(Config *config) {
    config->enabled = TRUE;
    config->valid = TRUE;
    config->target_fps = 90;
    config->logging = TRUE;
    config->pause_key = VK_SPACE;
    config->pause_mods = 0;
}

BOOL config_load(Config *config, const wchar_t *path) {
    DWORD attributes;
    int fps;
    if (config == NULL || path == NULL) return FALSE;
    attributes = GetFileAttributesW(path);
    if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        return FALSE;
    }

    /* A TRUE return means the INI existed, not that every setting was valid. */
    config->enabled = GetPrivateProfileIntW(L"fps_patch", L"enabled", config->enabled, path) != 0;
    fps = (int)GetPrivateProfileIntW(L"fps_patch", L"target_fps", config->target_fps, path);
    /* Ratios 3..6 are the complete-client schedules available above 30 FPS. */
    config->valid = fps >= 45 && fps <= 90 && fps % 15 == 0;
    config->target_fps = config->valid ? (u32)fps : 0u;
    config->logging = GetPrivateProfileIntW(L"fps_patch", L"logging", config->logging, path) != 0;
    load_pause_key(config,path);
    return TRUE;
}

