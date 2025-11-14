#include "VTKWidget.h"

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


VTKWidget::VTKWidget(QWidget* parent) 
    : QWidget(parent), m_interactor(nullptr) {
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_PaintOnScreen);
    setAttribute(Qt::WA_NativeWindow);
    setStyleSheet("QWidget { background-color: #0a0a0f; }");
}

void VTKWidget::setInteractor(vtkRenderWindowInteractor* interactor) {
    m_interactor = interactor;
}

void VTKWidget::mousePressEvent(QMouseEvent* event) {
    if (!m_interactor) return;
    
    m_interactor->SetEventInformationFlipY(
        event->x(), event->y(),
        (event->modifiers() & Qt::ControlModifier) > 0 ? 1 : 0,
        (event->modifiers() & Qt::ShiftModifier) > 0 ? 1 : 0
    );
    
    if (event->button() == Qt::LeftButton) {
        m_interactor->InvokeEvent(vtkCommand::LeftButtonPressEvent, nullptr);
    } else if (event->button() == Qt::MiddleButton) {
        m_interactor->InvokeEvent(vtkCommand::MiddleButtonPressEvent, nullptr);
    } else if (event->button() == Qt::RightButton) {
        m_interactor->InvokeEvent(vtkCommand::RightButtonPressEvent, nullptr);
    }
}

void VTKWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (!m_interactor) return;
    
    m_interactor->SetEventInformationFlipY(
        event->x(), event->y(),
        (event->modifiers() & Qt::ControlModifier) > 0 ? 1 : 0,
        (event->modifiers() & Qt::ShiftModifier) > 0 ? 1 : 0
    );
    
    if (event->button() == Qt::LeftButton) {
        m_interactor->InvokeEvent(vtkCommand::LeftButtonReleaseEvent, nullptr);
    } else if (event->button() == Qt::MiddleButton) {
        m_interactor->InvokeEvent(vtkCommand::MiddleButtonReleaseEvent, nullptr);
    } else if (event->button() == Qt::RightButton) {
        m_interactor->InvokeEvent(vtkCommand::RightButtonReleaseEvent, nullptr);
    }
}

void VTKWidget::mouseMoveEvent(QMouseEvent* event) {
    if (!m_interactor) return;
    
    m_interactor->SetEventInformationFlipY(
        event->x(), event->y(),
        (event->modifiers() & Qt::ControlModifier) > 0 ? 1 : 0,
        (event->modifiers() & Qt::ShiftModifier) > 0 ? 1 : 0
    );
    
    m_interactor->InvokeEvent(vtkCommand::MouseMoveEvent, nullptr);
}

void VTKWidget::wheelEvent(QWheelEvent* event) {
    if (!m_interactor) return;
    
    m_interactor->SetEventInformationFlipY(
        event->position().x(), event->position().y(),
        (event->modifiers() & Qt::ControlModifier) > 0 ? 1 : 0,
        (event->modifiers() & Qt::ShiftModifier) > 0 ? 1 : 0
    );
    
    // Forward wheel delta to VTK
    if (event->angleDelta().y() > 0) {
        m_interactor->InvokeEvent(vtkCommand::MouseWheelForwardEvent, nullptr);
    } else if (event->angleDelta().y() < 0) {
        m_interactor->InvokeEvent(vtkCommand::MouseWheelBackwardEvent, nullptr);
    }
}

void VTKWidget::enterEvent(QEvent* event) {
    if (m_interactor) {
        m_interactor->InvokeEvent(vtkCommand::EnterEvent, nullptr);
    }
    QWidget::enterEvent(event);
}

void VTKWidget::leaveEvent(QEvent* event) {
    if (m_interactor) {
        m_interactor->InvokeEvent(vtkCommand::LeaveEvent, nullptr);
    }
    QWidget::leaveEvent(event);
}