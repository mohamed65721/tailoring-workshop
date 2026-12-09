// Windows GUI adapter. The same Workshop functions serve GUI and console.
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <sstream>
#include <exception>
#include "Workshop.h"
#include "GUI.h"

namespace {
HWND mainWindow=nullptr, output=nullptr;
Workshop* model=nullptr;
std::ostringstream* transcript=nullptr;
HFONT normalFont=nullptr, monoFont=nullptr;
bool running=false;
struct CancelInput {};
struct PromptState { HWND edit; bool done, accepted; std::string value; };

HWND control(HWND parent,const char* cls,const char* text,DWORD style,int x,int y,int w,int h,int id=0,DWORD ex=0) {
    HWND c=CreateWindowExA(ex,cls,text,WS_CHILD|WS_VISIBLE|style,x,y,w,h,parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),GetModuleHandleA(nullptr),nullptr);
    SendMessageA(c,WM_SETFONT,reinterpret_cast<WPARAM>(normalFont),TRUE); return c;
}
void showText(const std::string& text) {
    std::string windowsText;
    for(char c:text) {if(c=='\n') windowsText+='\r'; windowsText+=c;}
    SetWindowTextA(output,windowsText.c_str());
    SendMessageA(output,EM_SETSEL,0,0);
    SendMessageA(output,EM_SCROLLCARET,0,0);
}
LRESULT CALLBACK promptProc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    if(msg==WM_NCCREATE) {
        auto* cs=reinterpret_cast<CREATESTRUCTA*>(lp);
        SetWindowLongPtrA(w,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
    }
    auto* state=reinterpret_cast<PromptState*>(GetWindowLongPtrA(w,GWLP_USERDATA));
    if(msg==WM_COMMAND && state && (LOWORD(wp)==IDOK || LOWORD(wp)==IDCANCEL)) {
        state->accepted=LOWORD(wp)==IDOK;
        if(state->accepted) {char buf[512]={}; GetWindowTextA(state->edit,buf,512);state->value=buf;}
        state->done=true;DestroyWindow(w);return 0;
    }
    if(msg==WM_CLOSE && state){state->done=true;DestroyWindow(w);return 0;}
    return DefWindowProcA(w,msg,wp,lp);
}
std::string guiInput(const std::string& prompt) {
    if(transcript) showText(transcript->str());
    PromptState state={nullptr,false,false,""};
    RECT r; GetWindowRect(mainWindow,&r);
    HWND w=CreateWindowExA(WS_EX_DLGMODALFRAME,"TailoringPrompt","Enter value",
        WS_POPUP|WS_CAPTION|WS_SYSMENU,r.left+70,r.top+100,510,180,mainWindow,nullptr,GetModuleHandleA(nullptr),&state);
    if(!w) throw CancelInput();
    control(w,"STATIC",prompt.c_str(),0,16,12,470,35);
    state.edit=control(w,"EDIT","",WS_TABSTOP|ES_AUTOHSCROLL,16,52,470,27,100,WS_EX_CLIENTEDGE);
    SendMessageA(state.edit,EM_SETLIMITTEXT,500,0);
    control(w,"BUTTON","OK",WS_TABSTOP|BS_DEFPUSHBUTTON,280,92,95,30,IDOK);
    control(w,"BUTTON","Cancel",WS_TABSTOP,390,92,95,30,IDCANCEL);
    EnableWindow(mainWindow,FALSE); ShowWindow(w,SW_SHOW);SetFocus(state.edit);
    MSG msg;
    while(!state.done) {
        int result=GetMessageA(&msg,nullptr,0,0);
        if(result<=0) {if(result==0) PostQuitMessage(static_cast<int>(msg.wParam));break;}
        if(msg.message==WM_KEYDOWN && msg.wParam==VK_RETURN) SendMessageA(w,WM_COMMAND,IDOK,0);
        else if(msg.message==WM_KEYDOWN && msg.wParam==VK_ESCAPE) SendMessageA(w,WM_COMMAND,IDCANCEL,0);
        else if(!IsDialogMessageA(w,&msg)){TranslateMessage(&msg);DispatchMessageA(&msg);}
    }
    if(IsWindow(w)) DestroyWindow(w);
    EnableWindow(mainWindow,TRUE);SetActiveWindow(mainWindow);
    if(!state.accepted) throw CancelInput();
    if(transcript) *transcript<<prompt<<state.value<<"\n";
    return state.value;
}
struct Action {const char* label; void (Workshop::*fn)();};
const Action actions[]={
    {"Add customer",&Workshop::addCustomer},{"Update customer",&Workshop::updateCustomer},
    {"Delete customer",&Workshop::deleteCustomer},{"Find customer",&Workshop::searchCustomer},
    {"List customers",&Workshop::listCustomers},{"Customer history",&Workshop::customerHistory},
    {"Place order",&Workshop::placeOrder},{"Find order (BST)",&Workshop::searchOrder},
    {"Update order",&Workshop::updateOrder},{"Cancel order",&Workshop::cancelOrder},
    {"Deliver order",&Workshop::deliverOrder},{"Delete order",&Workshop::deleteOrder},
    {"Next garment",&Workshop::viewNextGarment},{"Sew next (FIFO)",&Workshop::sewNextGarment},
    {"Undo last (LIFO)",&Workshop::undoLastFinished},{"Show queue",&Workshop::showQueue},
    {"Finished stack",&Workshop::showFinishedStack},{"Range search (B+)",&Workshop::searchRange},
    {"Statistics",&Workshop::showStatistics},{"Load sample data",&Workshop::loadSampleData}
};
void execute(int id) {
    std::ostringstream capture;
    std::streambuf* previous=std::cout.rdbuf(capture.rdbuf());
    transcript=&capture;inputProvider()=guiInput;
    try {
        if(id>=100 && id<120) (model->*actions[id-100].fn)();
        else if(id>=120 && id<=122) model->showOrdersTraversal(id-119);
        else if(id>=123 && id<=125) model->showSortedOrders(static_cast<SortKey>(id-123));
    } catch(const CancelInput&) {capture<<"\nAction cancelled.\n";}
      catch(const std::exception& e){capture<<"\nError: "<<e.what()<<"\n";}
      catch(...){capture<<"\nUnexpected error.\n";}
    inputProvider()=nullptr; transcript=nullptr;std::cout.rdbuf(previous);
    showText(capture.str());
}
LRESULT CALLBACK mainProc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg){
    case WM_CREATE: {
        control(w,"STATIC","TAILORING WORKSHOP  |  CS212 - Project 94",0,16,12,700,24);
        control(w,"STATIC","Customers / Orders / Workshop floor / Reports",0,16,39,700,22);
        for(int i=0;i<20;i++) control(w,"BUTTON",actions[i].label,WS_TABSTOP,
            16+(i%4)*184,70+(i/4)*36,176,30,100+i);
        const char* labels[]={"Inorder","Preorder","Postorder","Sort by due date","Sort by price","Sort by customer"};
        for(int i=0;i<6;i++) control(w,"BUTTON",labels[i],WS_TABSTOP,16+(i%4)*184,250+(i/4)*36,176,30,120+i);
        control(w,"BUTTON","Back to console",WS_TABSTOP,384,286,176,30,126);
        output=control(w,"EDIT","Select an action above. Load sample data to try the workshop.",
            ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL|ES_AUTOHSCROLL|WS_VSCROLL|WS_HSCROLL,
            16,330,728,300,200,WS_EX_CLIENTEDGE);
        SendMessageA(output,WM_SETFONT,reinterpret_cast<WPARAM>(monoFont),TRUE);
        return 0;
    }
    case WM_SIZE: if(output) MoveWindow(output,16,330,LOWORD(lp)>32?LOWORD(lp)-32:1,HIWORD(lp)>346?HIWORD(lp)-346:1,TRUE);return 0;
    case WM_GETMINMAXINFO: {auto* p=reinterpret_cast<MINMAXINFO*>(lp);p->ptMinTrackSize.x=790;p->ptMinTrackSize.y=520;return 0;}
    case WM_COMMAND: if(LOWORD(wp)==126){DestroyWindow(w);return 0;} if(LOWORD(wp)>=100&&LOWORD(wp)<=125){execute(LOWORD(wp));return 0;}break;
    case WM_CLOSE: DestroyWindow(w);return 0;
    case WM_DESTROY: running=false;output=nullptr;return 0;
    }
    return DefWindowProcA(w,msg,wp,lp);
}
}
void runGUI(Workshop& workshop) {
    HINSTANCE instance=GetModuleHandleA(nullptr);
    normalFont=reinterpret_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    monoFont=CreateFontA(-15,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,ANSI_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,FIXED_PITCH|FF_MODERN,"Consolas");
    WNDCLASSA wc={};wc.hInstance=instance;wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_BTNFACE+1);
    wc.lpfnWndProc=promptProc;wc.lpszClassName="TailoringPrompt";RegisterClassA(&wc);
    wc.lpfnWndProc=mainProc;wc.lpszClassName="TailoringMain";RegisterClassA(&wc);
    model=&workshop;
    mainWindow=CreateWindowExA(0,"TailoringMain","Tailoring Order Workshop",WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,CW_USEDEFAULT,800,720,nullptr,nullptr,instance,nullptr);
    if(!mainWindow){std::cout<<"Could not open GUI.\n";if(monoFont)DeleteObject(monoFont);return;}
    running=true;ShowWindow(mainWindow,SW_SHOW);UpdateWindow(mainWindow);
    MSG msg;
    while(running){int result=GetMessageA(&msg,nullptr,0,0);if(result<=0)break;TranslateMessage(&msg);DispatchMessageA(&msg);}
    if(IsWindow(mainWindow))DestroyWindow(mainWindow);
    if(monoFont)DeleteObject(monoFont);mainWindow=nullptr;model=nullptr;
}
#endif
