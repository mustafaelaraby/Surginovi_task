// Render3DTab.h - Native window with proper event handling
#ifndef RENDER3DTAB_H
#define RENDER3DTAB_H

#include <QWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QComboBox>
#include <QTimer>
#include "../../App/App.h"
#include "../VTKWidget/VTKWidget.h"
#include <memory>

// VTK includes
#include <vtkSmartPointer.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkActor.h>


class Render3DTab : public QWidget {
    Q_OBJECT

public:
    explicit Render3DTab(std::shared_ptr<App> app, QWidget *parent = nullptr);
    ~Render3DTab() override;

    void updateView();

protected:
    void showEvent(QShowEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void onResetCamera();
    void onToggleWireframe();
    void onOpacityChanged(int value);
    void onRenderModeChanged(int index);
    void onSaveSnapshot();
    void onRenderTimer();

private:
    std::shared_ptr<App> m_app;
    
    // VTK components
    VTKWidget* m_vtkContainer;
    vtkSmartPointer<vtkRenderer> m_renderer;
    vtkSmartPointer<vtkRenderWindow> m_renderWindow;
    vtkSmartPointer<vtkRenderWindowInteractor> m_interactor;
    vtkSmartPointer<vtkActor> m_lungActor;
    
    // UI controls
    QPushButton* m_resetCameraButton;
    QPushButton* m_wireframeButton;
    QPushButton* m_snapshotButton;
    QSlider* m_opacitySlider;
    QComboBox* m_renderModeCombo;
    QLabel* m_infoLabel;
    
    QTimer* m_renderTimer;
    bool m_wireframeMode;
    bool m_vtkInitialized;
    
    void setupUI();
    void initializeVTK();
    void create3DSurface();
};

#endif // RENDER3DTAB_H