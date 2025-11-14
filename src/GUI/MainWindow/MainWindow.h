/**
 * @file   src/GUI/MainWindow/MainWindow.h
 * @brief  Top-level window containing all tabs and the menu bar.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QIcon>
#include "../../App/App.h"
#include "../InputTab/InputTab.h"
#include "../ViewsTab/ViewsTab.h"
#include "../Render3DTab/Render3DTab.h"
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @class MainWindow
 * @brief Central Qt window – owns all tabs and forwards signals.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(std::shared_ptr<App> app, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDataLoaded();
    void onProcessingComplete();
    void onGenerateReport();

private:
    std::shared_ptr<App> m_app;
    QTabWidget*          m_tabWidget;
    InputTab*            m_inputTab;
    ViewsTab*            m_viewsTab;
    Render3DTab*         m_render3DTab;

    void setupUI();
    void createMenuBar();
};

#endif // MAINWINDOW_H