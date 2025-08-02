#include "MANIC.h"
#include <render/UIManager.h>
volatile std::sig_atomic_t g_SignalCaught = 0;

void SignalHandler(int signal){
    if(signal == SIGINT){
        g_SignalCaught = 1;
    }
}

int main(int argc, char* argv[]){
    std::signal(SIGINT, SignalHandler); // Ctrl+C
    MANIC::Logger::Init();
    MANIC::Application app;
    bool init_code = app.Init("MANIC", 1280, 720);
    std::shared_ptr<MANIC::UIManager> uim = app.GetUIManager();
    uim->AddPanel<MANIC::LayerManagerPanel>();
    uim->AddPanel<MANIC::InspectorPanel>();
    uim->AddPanel<MANIC::DrawingPanel>();
    uim->AddPanel<MANIC::DRCPanel>();
    uim->AddPanel<MANIC::Preview3DPanel>();
    if(!init_code) CORE_TRACE("Error initializing!");
    while(app.IsRunning()){
        if(g_SignalCaught || !app.Tick()) break;
    }
    app.Shutdown();
    return 0;
}