// App.h - Updated with 3D data access
#ifndef APP_H
#define APP_H

#include "../backend/IBackend/IBackend.h"
#include <memory>
#include <string>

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
    
    // 3D Rendering data access
    IBackend::ImageType::Pointer getImage() const { return m_backend->getImage(); }
    IBackend::MaskType::Pointer getLungMask() const { return m_backend->getLungMask(); }

private:
    std::unique_ptr<IBackend> m_backend;
    std::string m_lastError;
    std::string m_outputDirectory;
};

#endif // APP_H