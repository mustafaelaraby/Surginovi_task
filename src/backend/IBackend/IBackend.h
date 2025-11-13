#ifndef IBACKEND_H
#define IBACKEND_H

#include <string>
#include <map>
#include <memory>

/**
 * @brief Pure interface for backend operations
 * This allows the backend to be completely independent of any frontend framework
 */
class IBackend {
public:
    struct PatientInfo {
        std::string patientID;
        std::string patientName;
        std::string studyDate;
        std::string studyTime;
        std::string modality;
    };

    struct ImageMetrics {
        double minHU;
        double maxHU;
        double meanHU;
        double stdDevHU;
        long lungVoxelCount;
    };

    struct VolumeData {
        double totalVolumeCm3;
        double lungVolumeCm3;
        double voxelVolumeCm3;
        double sliceThicknessMm;
        double pixelSpacingX;
        double pixelSpacingY;
        long totalVoxels;
        long lungVoxels;
    };

    struct ProcessingResult {
        bool success;
        std::string errorMessage;
        PatientInfo patientInfo;
        ImageMetrics imageMetrics;
        VolumeData volumeData;
        std::string outputDirectory;
    };

    virtual ~IBackend() = default;

    // Core operations
    virtual bool loadDicomSeries(const std::string& dicomDirectory) = 0;
    virtual ProcessingResult processAndGenerateOutputs(const std::string& outputDirectory) = 0;
    
    // Getters
    virtual PatientInfo getPatientInfo() const = 0;
    virtual ImageMetrics getImageMetrics() const = 0;
    virtual VolumeData getVolumeData() const = 0;
    virtual bool isDataLoaded() const = 0;
};

#endif // IBACKEND_H