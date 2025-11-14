/**
 * @file   src/GUI/InputTab/InputTab.h
 * @brief  First tab – DICOM folder selection, loading, patient info.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef INPUTTAB_H
#define INPUTTAB_H

#include <QWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include "../../App/App.h"
#include <memory>

/**
 * @class InputTab
 * @brief UI for selecting DICOM & output folders and triggering the pipeline.
 *
 * All heavy work is performed in a **background thread** (`QtConcurrent`).
 */
class InputTab : public QWidget {
    Q_OBJECT
public:
    explicit InputTab(std::shared_ptr<App> app, QWidget *parent = nullptr);
    ~InputTab() = default;

signals:
    /** Emitted after a successful DICOM load. */
    void dataLoaded();

    /** Emitted after the full pipeline finishes. */
    void processingComplete();

public slots:
    void onBrowseDicom();

private slots:
    void onLoadDicom();
    void onProcess();

private:
    std::shared_ptr<App> m_app;

    // UI widgets
    QLineEdit*   m_dicomPathEdit;
    QLineEdit*   m_outputPathEdit;
    QLineEdit*   m_patientIDEdit;
    QLineEdit*   m_patientNameEdit;
    QLineEdit*   m_studyDateEdit;
    QLineEdit*   m_studyTimeEdit;
    QLineEdit*   m_modalityEdit;
    QTextEdit*   m_logText;
    QPushButton* m_loadButton;
    QPushButton* m_processButton;

    void setupUI();
    void updatePatientInfo();
    void log(const QString& message);
};

#endif // INPUTTAB_H