/**
 * @file   src/GUI/VTKWidget/VTKWidget.h
 * @brief  Thin wrapper that forwards Qt mouse/wheel events to VTK.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef VTKWIDGET_H
#define VTKWIDGET_H

#include <QWidget>
#include <vtkRenderWindowInteractor.h>
#include <QMouseEvent>   // ← MISSING
#include <QWheelEvent>    // ← MISSING

/**
 * @class VTKWidget
 * @brief Native Qt widget that owns a VTK `RenderWindow` via WinId.
 *
 * All mouse and wheel events are translated into VTK command events.
 */
class VTKWidget : public QWidget {
    Q_OBJECT
public:
    explicit VTKWidget(QWidget* parent = nullptr);

    /** @brief Attach a VTK interactor after the native window is created. */
    void setInteractor(vtkRenderWindowInteractor* interactor);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    vtkRenderWindowInteractor* m_interactor = nullptr;
};

#endif // VTKWIDGET_H