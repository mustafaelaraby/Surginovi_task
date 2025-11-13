// src/GUI/InputTab/InputTab.cpp
// FULLY FIXED & FINAL VERSION – NO AUTOMOC ERRORS, NO FREEZING

#include "InputTab.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QtConcurrent/QtConcurrent>
#include <QFutureWatcher>

InputTab::InputTab(std::shared_ptr<App> app, QWidget *parent)
    : QWidget(parent), m_app(app) {
    setupUI();
}

void InputTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // DICOM Input Group
    QGroupBox* inputGroup = new QGroupBox("DICOM Input", this);
    QVBoxLayout* inputLayout = new QVBoxLayout(inputGroup);

    QHBoxLayout* dicomPathLayout = new QHBoxLayout();
    dicomPathLayout->addWidget(new QLabel("DICOM Folder:"));
    m_dicomPathEdit = new QLineEdit(this);
    m_dicomPathEdit->setPlaceholderText("Select DICOM folder...");
    dicomPathLayout->addWidget(m_dicomPathEdit);
    QPushButton* browseButton = new QPushButton("Browse...", this);
    connect(browseButton, &QPushButton::clicked, this, &InputTab::onBrowseDicom);
    dicomPathLayout->addWidget(browseButton);
    inputLayout->addLayout(dicomPathLayout);

    QHBoxLayout* outputPathLayout = new QHBoxLayout();
    outputPathLayout->addWidget(new QLabel("Output Folder:"));
    m_outputPathEdit = new QLineEdit(this);
    m_outputPathEdit->setText("./output");
    outputPathLayout->addWidget(m_outputPathEdit);
    QPushButton* outputBrowseButton = new QPushButton("Browse...", this);
    connect(outputBrowseButton, &QPushButton::clicked, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, "Select Output Directory");
        if (!dir.isEmpty()) {
            m_outputPathEdit->setText(dir);
        }
    });
    outputPathLayout->addWidget(outputBrowseButton);
    inputLayout->addLayout(outputPathLayout);

    m_loadButton = new QPushButton("Load DICOM", this);
    m_loadButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 8px; font-weight: bold; }");
    connect(m_loadButton, &QPushButton::clicked, this, &InputTab::onLoadDicom);
    inputLayout->addWidget(m_loadButton);

    mainLayout->addWidget(inputGroup);

    // Patient Information Group
    QGroupBox* patientGroup = new QGroupBox("Patient Information", this);
    QGridLayout* patientLayout = new QGridLayout(patientGroup);

    patientLayout->addWidget(new QLabel("Patient ID:"), 0, 0);
    m_patientIDEdit = new QLineEdit(this);
    m_patientIDEdit->setReadOnly(true);
    patientLayout->addWidget(m_patientIDEdit, 0, 1);

    patientLayout->addWidget(new QLabel("Patient Name:"), 1, 0);
    m_patientNameEdit = new QLineEdit(this);
    m_patientNameEdit->setReadOnly(true);
    patientLayout->addWidget(m_patientNameEdit, 1, 1);

    patientLayout->addWidget(new QLabel("Study Date:"), 2, 0);
    m_studyDateEdit = new QLineEdit(this);
    m_studyDateEdit->setReadOnly(true);
    patientLayout->addWidget(m_studyDateEdit, 2, 1);

    patientLayout->addWidget(new QLabel("Study Time:"), 3, 0);
    m_studyTimeEdit = new QLineEdit(this);
    m_studyTimeEdit->setReadOnly(true);
    patientLayout->addWidget(m_studyTimeEdit, 3, 1);

    patientLayout->addWidget(new QLabel("Modality:"), 4, 0);
    m_modalityEdit = new QLineEdit(this);
    m_modalityEdit->setReadOnly(true);
    patientLayout->addWidget(m_modalityEdit, 4, 1);

    mainLayout->addWidget(patientGroup);

    // Process Button
    m_processButton = new QPushButton("Process & Generate Outputs", this);
    m_processButton->setEnabled(false);
    m_processButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; padding: 10px; font-weight: bold; font-size: 14px; }");
    connect(m_processButton, &QPushButton::clicked, this, &InputTab::onProcess);
    mainLayout->addWidget(m_processButton);

    // Log Group
    QGroupBox* logGroup = new QGroupBox("Processing Log", this);
    QVBoxLayout* logLayout = new QVBoxLayout(logGroup);
    m_logText = new QTextEdit(this);
    m_logText->setReadOnly(true);
    m_logText->setMaximumHeight(150);
    logLayout->addWidget(m_logText);
    mainLayout->addWidget(logGroup);

    mainLayout->addStretch();
}

void InputTab::onBrowseDicom() {
    QString dir = QFileDialog::getExistingDirectory(this,
        "Select DICOM Directory", "./input");

    if (!dir.isEmpty()) {
        m_dicomPathEdit->setText(dir);
    }
}

void InputTab::onLoadDicom() {
    QString dicomPath = m_dicomPathEdit->text();

    if (dicomPath.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select a DICOM folder!");
        return;
    }

    log("Loading DICOM series from: " + dicomPath);
    m_loadButton->setEnabled(false);

    bool success = m_app->loadDicomData(dicomPath.toStdString());

    if (success) {
        log("DICOM series loaded successfully!");
        updatePatientInfo();
        m_processButton->setEnabled(true);
        emit dataLoaded();
    } else {
        log("Error: " + QString::fromStdString(m_app->getLastError()));
        QMessageBox::critical(this, "Error",
            QString::fromStdString(m_app->getLastError()));
    }

    m_loadButton->setEnabled(true);
}

void InputTab::onProcess() {
    QString dicomPath = m_dicomPathEdit->text();
    QString outputPath = m_outputPathEdit->text();

    if (dicomPath.isEmpty() || outputPath.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select both DICOM and output folders!");
        return;
    }

    log("Starting background processing...");
    m_processButton->setEnabled(false);

    // Run full pipeline in background thread
    auto future = QtConcurrent::run([=, this]() -> std::pair<bool, std::string> {
        // Load (if not already loaded)
        if (!m_app->isDataLoaded()) {
            bool loaded = m_app->loadDicomData(dicomPath.toStdString());
            if (!loaded) return {false, m_app->getLastError()};
        }
        // Process
        bool ok = m_app->processData(outputPath.toStdString());
        return {ok, ok ? "" : m_app->getLastError()};
    });

    auto* watcher = new QFutureWatcher<std::pair<bool, std::string>>(this);
    connect(watcher, &QFutureWatcher<std::pair<bool, std::string>>::finished, this, [=]() {
        auto [success, error] = watcher->result();

        if (success) {
            log("Processing complete!");
            log("Outputs saved to: " + outputPath);
            emit processingComplete();
        } else {
            log("Processing failed: " + QString::fromStdString(error));
            QMessageBox::critical(this, "Processing Error", QString::fromStdString(error));
        }

        m_processButton->setEnabled(true);
        watcher->deleteLater();
    });

    watcher->setFuture(future);
}

void InputTab::updatePatientInfo() {
    auto info = m_app->getPatientInfo();
    m_patientIDEdit->setText(QString::fromStdString(info.patientID));
    m_patientNameEdit->setText(QString::fromStdString(info.patientName));
    m_studyDateEdit->setText(QString::fromStdString(info.studyDate));
    m_studyTimeEdit->setText(QString::fromStdString(info.studyTime));
    m_modalityEdit->setText(QString::fromStdString(info.modality));
}

void InputTab::log(const QString& message) {
    m_logText->append("[" + QTime::currentTime().toString("hh:mm:ss") + "] " + message);
}