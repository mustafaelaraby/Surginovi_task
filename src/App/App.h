// App.h
#ifndef APP_H
#define APP_H

#include "../backend/IBackend/IBackend.h"
#include <memory>
#include <string>

/**
 * @brief Bridge class between backend and frontend
 * This class orchestrates the application flow and provides a clean interface
 * for the frontend to communicate with the backend
 */
class App {
public:
    App(std::unique_ptr<IBackend> backend);
    ~App() = default;

    // Backend operations
    bool loadDicomData(const std::string& dicomDirectory);
    bool processData(const std::string& outputDirectory);
    
    // Getters for frontend
    IBackend::PatientInfo getPatientInfo() const;
    IBackend::ImageMetrics getImageMetrics() const;
    IBackend::VolumeData getVolumeData() const;
    std::string getLastError() const;
    bool isDataLoaded() const;
    
    // Output paths
    std::string getAxialImagePath() const;
    std::string getCoronalImagePath() const;
    std::string getSagittalImagePath() const;
    std::string get3DImagePath() const;
    std::string getOutputDirectory() const;

private:
    std::unique_ptr<IBackend> m_backend;
    std::string m_lastError;
    std::string m_outputDirectory;
};

#endif // APP_H