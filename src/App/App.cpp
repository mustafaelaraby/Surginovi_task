// App.cpp
#include "App.h"

App::App(std::unique_ptr<IBackend> backend) 
    : m_backend(std::move(backend)) {}

bool App::loadDicomData(const std::string& dicomDirectory) {
    m_lastError.clear();
    
    bool success = m_backend->loadDicomSeries(dicomDirectory);
    if (!success) {
        m_lastError = "Failed to load DICOM series from: " + dicomDirectory;
    }
    
    return success;
}

bool App::processData(const std::string& outputDirectory) {
    m_lastError.clear();
    m_outputDirectory = outputDirectory;
    
    auto result = m_backend->processAndGenerateOutputs(outputDirectory);
    
    if (!result.success) {
        m_lastError = result.errorMessage;
    }
    
    return result.success;
}

IBackend::PatientInfo App::getPatientInfo() const {
    return m_backend->getPatientInfo();
}

IBackend::ImageMetrics App::getImageMetrics() const {
    return m_backend->getImageMetrics();
}

IBackend::VolumeData App::getVolumeData() const {
    return m_backend->getVolumeData();
}

std::string App::getLastError() const {
    return m_lastError;
}

bool App::isDataLoaded() const {
    return m_backend->isDataLoaded();
}

std::string App::getAxialImagePath() const {
    return m_outputDirectory + "/output_axial.png";
}

std::string App::getCoronalImagePath() const {
    return m_outputDirectory + "/output_coronal.png";
}

std::string App::getSagittalImagePath() const {
    return m_outputDirectory + "/output_sagittal.png";
}

std::string App::get3DImagePath() const {
    return m_outputDirectory + "/output_3d_lungs.png";
}

std::string App::getOutputDirectory() const {
    return m_outputDirectory;
}