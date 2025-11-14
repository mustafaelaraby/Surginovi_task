/**
 * @file   src/backend/core/DicomProcessor/DicomProcessor.h
 * @brief  Loads a single DICOM series and extracts metadata.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef DICOM_PROCESSOR_H
#define DICOM_PROCESSOR_H

#include <itkImage.h>
#include <itkImageSeriesReader.h>
#include <itkGDCMImageIO.h>
#include <itkGDCMSeriesFileNames.h>
#include <itkMetaDataObject.h>
#include <string>
#include <map>

/**
 * @class DicomProcessor
 * @brief Reads a DICOM series with GDCM and builds an ITK 3-D image.
 *
 * The class is **stateless** after construction – all results are accessed
 * via `getImage()` and `getMetadata()`.
 */
class DicomProcessor {
public:
    /** 3-D short image (Hounsfield units). */
    using ImageType = itk::Image<short, 3>;

    /** ITK series reader type. */
    using ReaderType = itk::ImageSeriesReader<ImageType>;

    /**
     * @brief Constructor – stores the folder path.
     * @param dicomDirectory Path to the folder containing the series.
     */
    explicit DicomProcessor(const std::string& dicomDirectory);

    /** @brief Destructor – default. */
    ~DicomProcessor() = default;

    /**
     * @brief Executes the full GDCM/ITK loading pipeline.
     * @return `true` on success.
     * @throw itk::ExceptionObject on failure (caught internally and logged).
     */
    bool loadDicomSeries();

    /** @brief Returns the loaded 3-D image. */
    ImageType::Pointer getImage() const { return m_image; }

    /** @brief DICOM tag → value map (string). */
    std::map<std::string, std::string> getMetadata() const { return m_metadata; }

    /** @brief Prints metadata to `std::cout`. */
    void printMetadata() const;

private:
    std::string m_dicomDirectory;                     ///< Input folder
    ImageType::Pointer m_image;                       ///< Resulting volume
    std::map<std::string, std::string> m_metadata;    ///< Tag → value

    /** @brief Fill `m_metadata` from the reader's dictionary. */
    void extractMetadata(ReaderType::Pointer reader);

    /**
     * @brief Helper to read a single tag safely.
     * @return Value string or "N/A".
     */
    std::string getMetaDataValue(const itk::MetaDataDictionary& dict,
                                 const std::string& key) const;
};

#endif // DICOM_PROCESSOR_H