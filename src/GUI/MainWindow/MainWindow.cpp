// MainWindow.cpp
#include "MainWindow.h"
#include "../PDFReportGenerator/PDFReportGenerator.h"
#include <QMenuBar>
#include <QMessageBox>
#include <QFileDialog>
#include <QVBoxLayout>

MainWindow::MainWindow(std::shared_ptr<App> app, QWidget *parent)
    : QMainWindow(parent), m_app(app) {
    setupUI();
    createMenuBar();
    setWindowTitle("Surginovi Medical Imaging Tool");
    resize(1200, 800);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    // Create central widget and layout
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    
    // Create tab widget
    m_tabWidget = new QTabWidget(this);
    
    // Create tabs
    m_inputTab = new InputTab(m_app, this);
    m_viewsTab = new ViewsTab(m_app, this);
    m_render3DTab = new Render3DTab(m_app, this);
    
    // Add tabs
    m_tabWidget->addTab(m_inputTab, "Input & Processing");
    m_tabWidget->addTab(m_viewsTab, "2D Views");
    m_tabWidget->addTab(m_render3DTab, "3D Rendering");
    
    mainLayout->addWidget(m_tabWidget);
    setCentralWidget(centralWidget);
    
    // Connect signals
    connect(m_inputTab, &InputTab::dataLoaded, this, &MainWindow::onDataLoaded);
    connect(m_inputTab, &InputTab::processingComplete, this, &MainWindow::onProcessingComplete);
}

void MainWindow::createMenuBar() {
    QMenu* fileMenu = menuBar()->addMenu("&File");
    
    QAction* openAction = fileMenu->addAction("&Open DICOM Folder");
    connect(openAction, &QAction::triggered, m_inputTab, &InputTab::onBrowseDicom);
    
    QAction* generateReportAction = fileMenu->addAction("&Generate PDF Report");
    connect(generateReportAction, &QAction::triggered, this, &MainWindow::onGenerateReport);
    
    fileMenu->addSeparator();
    
    QAction* exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);
    
    QMenu* helpMenu = menuBar()->addMenu("&Help");
    QAction* aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "About", 
            "Surginovi Medical Imaging Tool v1.2.0\n"
            "Chest CT DICOM Analysis\n\n"
            "© 2024 Surginovi");
    });
}

void MainWindow::onDataLoaded() {
    m_viewsTab->setEnabled(false);
    m_render3DTab->setEnabled(false);
    QMessageBox::information(this, "Success", "DICOM data loaded successfully!");
}

void MainWindow::onProcessingComplete() {
    m_viewsTab->updateViews();
    m_render3DTab->updateView();
    m_viewsTab->setEnabled(true);
    m_render3DTab->setEnabled(true);
    
    QMessageBox::information(this, "Success", 
        "Processing complete! Check the '2D Views' and '3D Rendering' tabs.");
}

void MainWindow::onGenerateReport() {
    if (!m_app->isDataLoaded()) {
        QMessageBox::warning(this, "Warning", 
            "Please load and process DICOM data first!");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this,
        "Save PDF Report", 
        m_app->getOutputDirectory().c_str() + QString("/medical_report.pdf"),
        "PDF Files (*.pdf)");
    
    if (fileName.isEmpty()) {
        return;
    }
    
    try {
        PDFReportGenerator generator(m_app);
        generator.generateReport(fileName.toStdString());
        
        QMessageBox::information(this, "Success", 
            "PDF report generated successfully!");
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Error", 
            QString("Failed to generate report: %1").arg(ex.what()));
    }
}