// MedicalEngine.h - Updated with 3D data access
#ifndef MEDICAL_ENGINE_H
#define MEDICAL_ENGINE_H

#include "./IBackend/IBackend.h"
#include "../core/DicomProcessor/DicomProcessor.h"
#include "../core/ImageAnalyzer/ImageAnalyzer.h"
#include "../core/VolumeCalculator/VolumeCalculator.h"
#include "../core/Visualizer/Visualizer.h"
#include <memory>

class MedicalEngine : public IBackend {
public:
    MedicalEngine();
    ~MedicalEngine() override = default;

    bool loadDicomSeries(const std::string& dicomDirectory) override;
    ProcessingResult processAndGenerateOutputs(const std::string& outputDirectory) override;
    
    PatientInfo getPatientInfo() const override;
    ImageMetrics getImageMetrics() const override;
    VolumeData getVolumeData() const override;
    bool isDataLoaded() const override;
    
    // 3D Rendering data access
    ImageType::Pointer getImage() const override { return m_image; }
    MaskType::Pointer getLungMask() const override { return m_lungMask; }

private:
    std::unique_ptr<DicomProcessor> m_processor;
    ImageType::Pointer m_image;
    MaskType::Pointer m_lungMask;
    
    bool m_dataLoaded;
    PatientInfo m_patientInfo;
    ImageMetrics m_imageMetrics;
    VolumeData m_volumeData;

    void extractPatientInfo();
    void performImageAnalysis();
    void calculateVolumes();
    void generateVisualizations(const std::string& outputDir);
};

#endif // MEDICAL_ENGINE_H