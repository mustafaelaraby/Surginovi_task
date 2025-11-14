// Render3DTab.cpp - Native window with full mouse/wheel event handling
#include "Render3DTab.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QMouseEvent>
#include <QWheelEvent>

// VTK includes
#include <vtkImageData.h>
#include <vtkImageGaussianSmooth.h>
#include <vtkMarchingCubes.h>
#include <vtkWindowedSincPolyDataFilter.h>
#include <vtkPolyDataNormals.h>
#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkCamera.h>
#include <vtkWindowToImageFilter.h>
#include <vtkPNGWriter.h>
#include <vtkGenericRenderWindowInteractor.h>
#include <itkImageRegionConstIterator.h>



Render3DTab::Render3DTab(std::shared_ptr<App> app, QWidget *parent)
    : QWidget(parent), m_app(app), m_wireframeMode(false), m_vtkInitialized(false) {
    setupUI();
    
    // Delayed VTK initialization
    m_renderTimer = new QTimer(this);
    m_renderTimer->setInterval(16); // ~60 FPS
    connect(m_renderTimer, &QTimer::timeout, this, &Render3DTab::onRenderTimer);
}

Render3DTab::~Render3DTab() {
    if (m_renderTimer) {
        m_renderTimer->stop();
    }
    
    if (m_interactor) {
        m_interactor->TerminateApp();
    }
    
    if (m_renderWindow) {
        m_renderWindow->Finalize();
    }
}

void Render3DTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Title
    QLabel* titleLabel = new QLabel("<h2>Interactive 3D Lung Rendering</h2>", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    // Control panel
    QGroupBox* controlGroup = new QGroupBox("Rendering Controls", this);
    QHBoxLayout* controlLayout = new QHBoxLayout(controlGroup);
    
    // Reset camera button
    m_resetCameraButton = new QPushButton("Reset Camera", this);
    m_resetCameraButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 6px; }");
    connect(m_resetCameraButton, &QPushButton::clicked, this, &Render3DTab::onResetCamera);
    controlLayout->addWidget(m_resetCameraButton);
    
    // Wireframe toggle
    m_wireframeButton = new QPushButton("Toggle Wireframe", this);
    m_wireframeButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; padding: 6px; }");
    connect(m_wireframeButton, &QPushButton::clicked, this, &Render3DTab::onToggleWireframe);
    controlLayout->addWidget(m_wireframeButton);
    
    // Render mode combo
    controlLayout->addWidget(new QLabel("Render Mode:"));
    m_renderModeCombo = new QComboBox(this);
    m_renderModeCombo->addItem("Surface");
    m_renderModeCombo->addItem("Surface with Edges");
    m_renderModeCombo->addItem("Wireframe");
    m_renderModeCombo->addItem("Points");
    connect(m_renderModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &Render3DTab::onRenderModeChanged);
    controlLayout->addWidget(m_renderModeCombo);
    
    // Opacity slider
    controlLayout->addWidget(new QLabel("Opacity:"));
    m_opacitySlider = new QSlider(Qt::Horizontal, this);
    m_opacitySlider->setRange(0, 100);
    m_opacitySlider->setValue(95);
    m_opacitySlider->setMaximumWidth(150);
    connect(m_opacitySlider, &QSlider::valueChanged, this, &Render3DTab::onOpacityChanged);
    controlLayout->addWidget(m_opacitySlider);
    
    // Snapshot button
    m_snapshotButton = new QPushButton("Save Snapshot", this);
    m_snapshotButton->setStyleSheet("QPushButton { background-color: #FF9800; color: white; padding: 6px; }");
    connect(m_snapshotButton, &QPushButton::clicked, this, &Render3DTab::onSaveSnapshot);
    controlLayout->addWidget(m_snapshotButton);
    
    controlLayout->addStretch();
    mainLayout->addWidget(controlGroup);
    
    // VTK Container Widget (custom widget with event handling)
    m_vtkContainer = new VTKWidget(this);
    m_vtkContainer->setMinimumSize(800, 600);
    mainLayout->addWidget(m_vtkContainer);
    
    // Info label
    m_infoLabel = new QLabel(
        "<i>Left Mouse: Rotate | Middle Mouse: Pan | Right Mouse: Zoom | Scroll: Zoom</i>", 
        this);
    m_infoLabel->setAlignment(Qt::AlignCenter);
    m_infoLabel->setStyleSheet("QLabel { color: #666; margin: 10px; }");
    mainLayout->addWidget(m_infoLabel);
}

void Render3DTab::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    
    if (!m_vtkInitialized && m_vtkContainer->winId()) {
        initializeVTK();
    }
}

void Render3DTab::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    
    if (m_renderWindow && m_vtkInitialized) {
        int* size = m_renderWindow->GetSize();
        int newWidth = m_vtkContainer->width();
        int newHeight = m_vtkContainer->height();
        
        if (size[0] != newWidth || size[1] != newHeight) {
            m_renderWindow->SetSize(newWidth, newHeight);
            if (m_interactor) {
                m_interactor->SetSize(newWidth, newHeight);
            }
        }
    }
}

void Render3DTab::initializeVTK() {
    // Create render window
    m_renderWindow = vtkSmartPointer<vtkRenderWindow>::New();
    
    // Set the native window handle
    m_renderWindow->SetWindowId(reinterpret_cast<void*>(m_vtkContainer->winId()));
    m_renderWindow->SetSize(m_vtkContainer->width(), m_vtkContainer->height());
    m_renderWindow->SetPosition(0, 0);
    
    // Create renderer
    m_renderer = vtkSmartPointer<vtkRenderer>::New();
    m_renderer->SetBackground(0.1, 0.1, 0.15);
    m_renderWindow->AddRenderer(m_renderer);
    
    // Create interactor
    m_interactor = vtkSmartPointer<vtkGenericRenderWindowInteractor>::New();
    m_interactor->SetRenderWindow(m_renderWindow);
    m_interactor->SetSize(m_vtkContainer->width(), m_vtkContainer->height());
    
    // Set interactor style
    auto style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
    m_interactor->SetInteractorStyle(style);
    
    // Connect the interactor to our custom widget
    m_vtkContainer->setInteractor(m_interactor);
    
    // Initialize interactor
    m_interactor->Initialize();
    m_interactor->Enable();
    
    m_vtkInitialized = true;
    
    // Start render timer
    m_renderTimer->start();
}

void Render3DTab::onRenderTimer() {
    if (m_renderWindow && m_vtkInitialized && this->isVisible()) {
        m_renderWindow->Render();
    }
}

void Render3DTab::updateView() {
    if (!m_vtkInitialized) {
        initializeVTK();
    }
    
    if (!m_app->isDataLoaded()) {
        m_infoLabel->setText("<b>No data loaded. Please load and process DICOM data first.</b>");
        return;
    }
    
    m_infoLabel->setText("<i>Generating 3D surface... Please wait...</i>");
    QApplication::processEvents();
    
    create3DSurface();
    
    m_infoLabel->setText("<i>Left Mouse: Rotate | Middle Mouse: Pan | Right Mouse: Zoom | Scroll: Zoom</i>");
}

void Render3DTab::create3DSurface() {
    if (!m_vtkInitialized) {
        return;
    }
    
    // Remove old actor if exists
    if (m_lungActor) {
        m_renderer->RemoveActor(m_lungActor);
    }
    
    // Get lung mask from backend
    auto lungMask = m_app->getLungMask();
    
    if (!lungMask) {
        m_infoLabel->setText("<b>Error: No lung mask available. Please process data first.</b>");
        return;
    }
    
    // Convert ITK mask to VTK ImageData
    using MaskType = itk::Image<unsigned char, 3>;
    MaskType::SizeType size = lungMask->GetLargestPossibleRegion().GetSize();
    MaskType::SpacingType spacing = lungMask->GetSpacing();
    MaskType::PointType origin = lungMask->GetOrigin();
    
    auto vtkImage = vtkSmartPointer<vtkImageData>::New();
    vtkImage->SetDimensions(static_cast<int>(size[0]), 
                           static_cast<int>(size[1]), 
                           static_cast<int>(size[2]));
    vtkImage->SetSpacing(spacing[0], spacing[1], spacing[2]);
    vtkImage->SetOrigin(origin[0], origin[1], origin[2]);
    vtkImage->AllocateScalars(VTK_UNSIGNED_CHAR, 1);
    
    unsigned char* buffer = static_cast<unsigned char*>(vtkImage->GetScalarPointer());
    itk::ImageRegionConstIterator<MaskType> it(lungMask, lungMask->GetLargestPossibleRegion());
    size_t idx = 0;
    for (it.GoToBegin(); !it.IsAtEnd(); ++it, ++idx) {
        buffer[idx] = it.Get();
    }
    
    // Smooth the volume
    auto gaussian = vtkSmartPointer<vtkImageGaussianSmooth>::New();
    gaussian->SetInputData(vtkImage);
    gaussian->SetStandardDeviations(1.5, 1.5, 1.5);
    gaussian->Update();
    
    // Create surface using marching cubes
    auto surface = vtkSmartPointer<vtkMarchingCubes>::New();
    surface->SetInputConnection(gaussian->GetOutputPort());
    surface->SetValue(0, 127);
    surface->ComputeNormalsOn();
    surface->Update();
    
    // Smooth the surface
    auto smooth = vtkSmartPointer<vtkWindowedSincPolyDataFilter>::New();
    smooth->SetInputConnection(surface->GetOutputPort());
    smooth->SetNumberOfIterations(15);
    smooth->BoundarySmoothingOff();
    smooth->FeatureEdgeSmoothingOff();
    smooth->SetPassBand(0.1);
    smooth->NonManifoldSmoothingOn();
    smooth->NormalizeCoordinatesOn();
    smooth->Update();
    
    // Compute normals
    auto normals = vtkSmartPointer<vtkPolyDataNormals>::New();
    normals->SetInputConnection(smooth->GetOutputPort());
    normals->SetFeatureAngle(60.0);
    normals->Update();
    
    // Create mapper
    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(normals->GetOutputPort());
    mapper->ScalarVisibilityOff();
    
    // Create actor
    m_lungActor = vtkSmartPointer<vtkActor>::New();
    m_lungActor->SetMapper(mapper);
    
    // Set material properties
    m_lungActor->GetProperty()->SetColor(0.85, 0.75, 0.75);
    m_lungActor->GetProperty()->SetOpacity(0.95);
    m_lungActor->GetProperty()->SetSpecular(0.4);
    m_lungActor->GetProperty()->SetSpecularPower(30);
    m_lungActor->GetProperty()->SetInterpolationToPhong();
    
    // Add actor to renderer
    m_renderer->AddActor(m_lungActor);
    
    // Reset camera
    m_renderer->ResetCamera();
    m_renderer->GetActiveCamera()->Dolly(1.3);
    m_renderer->GetActiveCamera()->Azimuth(10);
    m_renderer->GetActiveCamera()->Elevation(5);
    
    // Render
    m_renderWindow->Render();
}

void Render3DTab::onResetCamera() {
    if (m_renderer && m_lungActor) {
        m_renderer->ResetCamera();
        m_renderer->GetActiveCamera()->Dolly(1.3);
        m_renderer->GetActiveCamera()->Azimuth(10);
        m_renderer->GetActiveCamera()->Elevation(5);
        m_renderWindow->Render();
    }
}

void Render3DTab::onToggleWireframe() {
    if (m_lungActor) {
        m_wireframeMode = !m_wireframeMode;
        if (m_wireframeMode) {
            m_lungActor->GetProperty()->SetRepresentationToWireframe();
            m_lungActor->GetProperty()->SetLineWidth(1.5);
        } else {
            m_lungActor->GetProperty()->SetRepresentationToSurface();
        }
        m_renderWindow->Render();
    }
}

void Render3DTab::onOpacityChanged(int value) {
    if (m_lungActor) {
        double opacity = value / 100.0;
        m_lungActor->GetProperty()->SetOpacity(opacity);
        m_renderWindow->Render();
    }
}

void Render3DTab::onRenderModeChanged(int index) {
    if (!m_lungActor) return;
    
    switch (index) {
        case 0: // Surface
            m_lungActor->GetProperty()->SetRepresentationToSurface();
            m_lungActor->GetProperty()->EdgeVisibilityOff();
            break;
        case 1: // Surface with Edges
            m_lungActor->GetProperty()->SetRepresentationToSurface();
            m_lungActor->GetProperty()->EdgeVisibilityOn();
            m_lungActor->GetProperty()->SetEdgeColor(0.2, 0.2, 0.2);
            break;
        case 2: // Wireframe
            m_lungActor->GetProperty()->SetRepresentationToWireframe();
            m_lungActor->GetProperty()->SetLineWidth(1.5);
            break;
        case 3: // Points
            m_lungActor->GetProperty()->SetRepresentationToPoints();
            m_lungActor->GetProperty()->SetPointSize(2.0);
            break;
    }
    m_renderWindow->Render();
}

void Render3DTab::onSaveSnapshot() {
    QString fileName = QFileDialog::getSaveFileName(this,
        "Save 3D Snapshot", 
        QString::fromStdString(m_app->getOutputDirectory()) + "/3d_snapshot.png",
        "PNG Files (*.png)");
    
    if (fileName.isEmpty()) return;
    
    // Capture window to image
    auto windowToImage = vtkSmartPointer<vtkWindowToImageFilter>::New();
    windowToImage->SetInput(m_renderWindow);
    windowToImage->SetInputBufferTypeToRGBA();
    windowToImage->ReadFrontBufferOff();
    windowToImage->Update();
    
    // Write to file
    auto writer = vtkSmartPointer<vtkPNGWriter>::New();
    writer->SetFileName(fileName.toStdString().c_str());
    writer->SetInputConnection(windowToImage->GetOutputPort());
    writer->Write();
    
    QMessageBox::information(this, "Success", "Snapshot saved successfully!");
}