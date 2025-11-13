// Render3DTab.cpp
#include "Render3DTab.h"
#include <QVBoxLayout>
#include <QPixmap>
#include <QScrollArea>
#include <qfile.h>

Render3DTab::Render3DTab(std::shared_ptr<App> app, QWidget *parent)
    : QWidget(parent), m_app(app) {
    setupUI();
}

void Render3DTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QLabel* titleLabel = new QLabel("<h2>3D Lung Surface Rendering</h2>", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    m_3DLabel = new QLabel(this);
    m_3DLabel->setMinimumSize(800, 600);
    m_3DLabel->setAlignment(Qt::AlignCenter);
    m_3DLabel->setScaledContents(true);
    m_3DLabel->setStyleSheet("QLabel { border: 2px solid #444; background-color: #0a0a0f; }");
    
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidget(m_3DLabel);
    scrollArea->setWidgetResizable(true);
    
    mainLayout->addWidget(scrollArea);
    
    QLabel* infoLabel = new QLabel(
        "<i>This view shows a 3D surface reconstruction of the segmented lung tissue.</i>", 
        this);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setStyleSheet("QLabel { color: #666; margin: 10px; }");
    mainLayout->addWidget(infoLabel);
}

void Render3DTab::updateView() {
QString path = QString::fromStdString(m_app->get3DImagePath());
    QPixmap pixmap(path);

    if (!pixmap.isNull()) {
        m_3DLabel->setPixmap(pixmap.scaled(m_3DLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        QFile file(path);
        m_3DLabel->setText(file.exists() ?
            "3D image failed to load (corrupted)" :
            QString("3D file not found:\n%1").arg(path));
    }
}