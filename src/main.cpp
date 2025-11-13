// main.cpp (Qt version)
#include "GUI/MainWindow/MainWindow.h"
#include "App/App.h"
#include "backend/MedicalEngine/MedicalEngine.h"
#include <QApplication>
#include <memory>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Set application info
    QApplication::setApplicationName("Surginovi Medical Imaging Tool");
    QApplication::setApplicationVersion("1.2.0");
    QApplication::setOrganizationName("Surginovi");
    
    // Create backend
    auto backend = std::make_unique<MedicalEngine>();
    
    // Create application bridge
    auto appBridge = std::make_shared<App>(std::move(backend));
    
    // Create and show main window
    MainWindow mainWindow(appBridge);
    mainWindow.show();
    
    return app.exec();
}