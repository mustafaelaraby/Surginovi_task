// ViewsTab.cpp
#include "ViewsTab.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QPixmap>
#include <QScrollArea>
#include <sstream>
#include <iomanip>

ViewsTab::ViewsTab(std::shared_ptr<App> app, QWidget *parent)
    : QWidget(parent), m_app(app) {
    setupUI();
}

void ViewsTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Statistics Group
    QGroupBox* statsGroup = new QGroupBox("Image Statistics & Volume Metrics", this);
    QVBoxLayout* statsLayout = new QVBoxLayout(statsGroup);
    m_statisticsText = new QTextEdit(this);
    m_statisticsText->setReadOnly(true);
    m_statisticsText->setMaximumHeight(200);
    m_statisticsText->setStyleSheet("QTextEdit { font-family: 'Courier New'; font-size: 10pt; }");
    statsLayout->addWidget(m_statisticsText);
    mainLayout->addWidget(statsGroup);
    
    // 2D Views Group
    QGroupBox* viewsGroup = new QGroupBox("2D Cross-Sectional Views (Lung Window)", this);
    QHBoxLayout* viewsLayout = new QHBoxLayout(viewsGroup);
    
    // Axial View
    QVBoxLayout* axialLayout = new QVBoxLayout();
    axialLayout->addWidget(new QLabel("<b>Axial View</b>", this), 0, Qt::AlignCenter);
    m_axialLabel = new QLabel(this);
    m_axialLabel->setMinimumSize(300, 300);
    m_axialLabel->setScaledContents(true);
    m_axialLabel->setStyleSheet("QLabel { border: 2px solid #ccc; background-color: black; }");
    QScrollArea* axialScroll = new QScrollArea(this);
    axialScroll->setWidget(m_axialLabel);
    axialScroll->setWidgetResizable(true);
    axialLayout->addWidget(axialScroll);
    viewsLayout->addLayout(axialLayout);
    
    // Coronal View
    QVBoxLayout* coronalLayout = new QVBoxLayout();
    coronalLayout->addWidget(new QLabel("<b>Coronal View</b>", this), 0, Qt::AlignCenter);
    m_coronalLabel = new QLabel(this);
    m_coronalLabel->setMinimumSize(300, 300);
    m_coronalLabel->setScaledContents(true);
    m_coronalLabel->setStyleSheet("QLabel { border: 2px solid #ccc; background-color: black; }");
    QScrollArea* coronalScroll = new QScrollArea(this);
    coronalScroll->setWidget(m_coronalLabel);
    coronalScroll->setWidgetResizable(true);
    coronalLayout->addWidget(coronalScroll);
    viewsLayout->addLayout(coronalLayout);
    
    // Sagittal View
    QVBoxLayout* sagittalLayout = new QVBoxLayout();
    sagittalLayout->addWidget(new QLabel("<b>Sagittal View</b>", this), 0, Qt::AlignCenter);
    m_sagittalLabel = new QLabel(this);
    m_sagittalLabel->setMinimumSize(300, 300);
    m_sagittalLabel->setScaledContents(true);
    m_sagittalLabel->setStyleSheet("QLabel { border: 2px solid #ccc; background-color: black; }");
    QScrollArea* sagittalScroll = new QScrollArea(this);
    sagittalScroll->setWidget(m_sagittalLabel);
    sagittalScroll->setWidgetResizable(true);
    sagittalLayout->addWidget(sagittalScroll);
    viewsLayout->addLayout(sagittalLayout);
    
    mainLayout->addWidget(viewsGroup);
}

void ViewsTab::updateViews() {
    loadImage(m_axialLabel, m_app->getAxialImagePath());
    loadImage(m_coronalLabel, m_app->getCoronalImagePath());
    loadImage(m_sagittalLabel, m_app->getSagittalImagePath());
    updateStatistics();
}

void ViewsTab::loadImage(QLabel* label, const std::string& imagePath) {
    QPixmap pixmap(QString::fromStdString(imagePath));
    if (!pixmap.isNull()) {
        label->setPixmap(pixmap);
    } else {
        label->setText("Image not found");
    }
}

void ViewsTab::updateStatistics() {
    auto imageMetrics = m_app->getImageMetrics();
    auto volumeData = m_app->getVolumeData();
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    
    oss << "========== IMAGE STATISTICS ==========\n";
    oss << "Min HU:              " << imageMetrics.minHU << "\n";
    oss << "Max HU:              " << imageMetrics.maxHU << "\n";
    oss << "Mean HU:             " << imageMetrics.meanHU << "\n";
    oss << "Std Dev HU:          " << imageMetrics.stdDevHU << "\n";
    oss << "Lung Voxel Count:    " << imageMetrics.lungVoxelCount << "\n\n";
    
    oss << "========== VOLUME METRICS ==========\n";
    oss << "Pixel Spacing:       " << volumeData.pixelSpacingX << " x " 
        << volumeData.pixelSpacingY << " mm\n";
    oss << "Slice Thickness:     " << volumeData.sliceThicknessMm << " mm\n";
    oss << "Voxel Volume:        " << volumeData.voxelVolumeCm3 << " cm³\n";
    oss << "Total Voxels:        " << volumeData.totalVoxels << "\n";
    oss << "Total Volume:        " << volumeData.totalVolumeCm3 << " cm³\n";
    oss << "Lung Voxels:         " << volumeData.lungVoxels << "\n";
    oss << "Lung Volume:         " << volumeData.lungVolumeCm3 << " cm³\n";
    oss << "=====================================\n";
    
    m_statisticsText->setText(QString::fromStdString(oss.str()));
}