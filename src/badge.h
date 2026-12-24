static HWND badge;
static LRESULT CALLBACK badge_proc(HWND w,UINT msg,WPARAM wp,LPARAM lp){
    if(msg==WM_NCHITTEST) return HTTRANSPARENT;
    if(msg==WM_PAINT){
        PAINTSTRUCT ps;
        HDC dc=BeginPaint(w,&ps);
        RECT r; GetClientRect(w,&r);
        int h=r.bottom;
        SetDCBrushColor(dc,RGB(14,23,30));
        FillRect(dc,&r,(HBRUSH)GetStockObject(DC_BRUSH));
        SetBkMode(dc,TRANSPARENT);
        SetTextColor(dc,RGB(247,225,171));
        HFONT font=CreateFontW(-h*56/100,0,0,0,600,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
        HGDIOBJ old=SelectObject(dc,font);
        DrawTextW(dc,L"P A U S E D",-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        SelectObject(dc,old); DeleteObject(font);
        EndPaint(w,&ps);return 0;
    }
    if(msg==WM_NCDESTROY) badge=NULL;
    return DefWindowProcW(w,msg,wp,lp);
}
static void update_badge(void){
    if(!pause_owner && !badge) return;
    HWND game=GetForegroundWindow();
    DWORD pid=0; GetWindowThreadProcessId(game,&pid);
    RECT r; POINT pt={0,0};
    if(!pause_owner || *(u8 **)(g_game->module+g_game->pause_root_rva)!=pause_owner ||
       pause_owner[g_game->pause_flag_offset]!=1 || pid!=GetCurrentProcessId() ||
       !GetClientRect(game,&r) || r.bottom<300 || !ClientToScreen(game,&pt)){
        if(badge) DestroyWindow(badge);
        return;
    }
    int h=r.bottom/32; if(h<26)h=26; if(h>56)h=56;
    int width=h*4,x=pt.x+(r.right-width)/2,y=pt.y+h/2;
    if(!badge){
        WNDCLASSW wc={0}; wc.lpfnWndProc=badge_proc;
        wc.hInstance=GetModuleHandleW(NULL); wc.lpszClassName=L"TW_TacticalLabel";
        if(!RegisterClassW(&wc) && GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return;
        badge=CreateWindowExW(WS_EX_LAYERED|WS_EX_NOACTIVATE|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW,
            wc.lpszClassName,L"",WS_POPUP,x,y,width,h,game,NULL,wc.hInstance,NULL);
        if(!badge)return;
        SetLayeredWindowAttributes(badge,0,213,LWA_ALPHA);
        ShowWindow(badge,SW_SHOWNOACTIVATE); UpdateWindow(badge);
    }else{
        RECT a; GetWindowRect(badge,&a);
        if(a.left!=x || a.top!=y || a.bottom-a.top!=h)
            SetWindowPos(badge,NULL,x,y,width,h,SWP_NOACTIVATE|SWP_NOZORDER);
    }
}
