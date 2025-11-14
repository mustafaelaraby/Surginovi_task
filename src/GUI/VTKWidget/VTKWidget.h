#ifndef VTKWIDGET_H
#define VTKWIDGET_H


#include <QWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QComboBox>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QMouseEvent>
#include <QWheelEvent>



#include "../../App/App.h"
#include <memory>

// VTK includes
#include <vtkSmartPointer.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkActor.h>

class VTKWidget : public QWidget {
    Q_OBJECT
public:
    explicit VTKWidget(QWidget* parent = nullptr);
    void setInteractor(vtkRenderWindowInteractor* interactor);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    vtkRenderWindowInteractor* m_interactor;
};



#endif // VTKWIDGET_H