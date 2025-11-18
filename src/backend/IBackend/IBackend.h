/**
 * @file   src/backend/IBackend/IBackend.h
 * @brief  Pure abstract interface for all processing back-ends.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef IBACKEND_H
#define IBACKEND_H

#include <string>
#include <map>
#include <memory>
#include <itkImage.h>
#include <itkSmartPointer.h>

/**
 * @class IBackend
 * @brief Abstract base for every medical-imaging engine.
 *
 * All concrete engines (currently only `MedicalEngine`) must implement
 * the two core operations and provide read-only access to results.
 */
class IBackend {
public:
    /** ITK 3-D short image type. */
    using ImageType = itk::Image<short, 3>;

    /** ITK binary mask type (0/255). */
    using MaskType  = itk::Image<unsigned char, 3>;

    /** @struct PatientInfo  Patient meta-data from DICOM tags. */
    struct PatientInfo {
        std::string patientID;
        std::string patientName;
        std::string studyDate;
        std::string studyTime;
        std::string modality;
    };

    /** @struct ImageMetrics  HU statistics of the whole volume. */
    struct ImageMetrics {
        double minHU;
        double maxHU;
        double meanHU;
        double stdDevHU;
        long   lungVoxelCount;
    };

    /** @struct VolumeData  Physical volume calculations. */
    struct VolumeData {
        double totalVolumeCm3;
        double lungVolumeCm3;
        double voxelVolumeCm3;
        double sliceThicknessMm;
        double pixelSpacingX;
        double pixelSpacingY;
        long   totalVoxels;
        long   lungVoxels;
    };

    /** @struct ProcessingResult  Return type of the full pipeline. */
    struct ProcessingResult {
        bool        success;
        std::string errorMessage;
        PatientInfo patientInfo;
        ImageMetrics imageMetrics;
        VolumeData   volumeData;
        std::string  outputDirectory;
    };

    /** @brief Virtual destructor. */
    virtual ~IBackend() = default;

    /** @brief Load a DICOM series from a folder. */
    virtual bool loadDicomSeries(const std::string& dicomDirectory) = 0;

    /** @brief Run segmentation, statistics, visualisation, and write files. */
    virtual ProcessingResult processAndGenerateOutputs(const std::string& outputDirectory) = 0;

    // ---------- Getters ----------
    virtual PatientInfo   getPatientInfo()   const = 0;
    virtual ImageMetrics  getImageMetrics()  const = 0;
    virtual VolumeData    getVolumeData()    const = 0;
    virtual bool          isDataLoaded()     const = 0;

    // ---------- Direct ITK access for rendering ----------
    virtual ImageType::Pointer getImage()    const = 0;
    virtual MaskType::Pointer  getLungMask() const = 0;
};

#endif // IBACKEND_H