// Render3DTab.h
#ifndef RENDER3DTAB_H
#define RENDER3DTAB_H

#include <QWidget>
#include <QLabel>
#include "../../App/App.h"
#include <memory>

class Render3DTab : public QWidget {
    Q_OBJECT

public:
    explicit Render3DTab(std::shared_ptr<App> app, QWidget *parent = nullptr);
    ~Render3DTab() = default;

    void updateView();

private:
    std::shared_ptr<App> m_app;
    QLabel* m_3DLabel;
    
    void setupUI();
};

#endif // RENDER3DTAB_H