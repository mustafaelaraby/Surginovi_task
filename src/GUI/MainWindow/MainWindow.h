// MainWindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include "../../App/App.h"
#include "../InputTab/InputTab.h"
#include "../ViewsTab/ViewsTab.h"
#include "../Render3DTab/Render3DTab.h"
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(std::shared_ptr<App> app, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDataLoaded();
    void onProcessingComplete();
    void onGenerateReport();

private:
    std::shared_ptr<App> m_app;
    QTabWidget* m_tabWidget;
    InputTab* m_inputTab;
    ViewsTab* m_viewsTab;
    Render3DTab* m_render3DTab;
    
    void setupUI();
    void createMenuBar();
};

#endif // MAINWINDOW_H