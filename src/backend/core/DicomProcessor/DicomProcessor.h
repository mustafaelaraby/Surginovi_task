#ifndef DICOM_PROCESSOR_H
#define DICOM_PROCESSOR_H

#include <itkImage.h>
#include <itkImageSeriesReader.h>
#include <itkGDCMImageIO.h>
#include <itkGDCMSeriesFileNames.h>
#include <itkMetaDataObject.h>
#include <string>
#include <map>

class DicomProcessor {
public:
    using ImageType = itk::Image<short, 3>;
    using ReaderType = itk::ImageSeriesReader<ImageType>;
    
    DicomProcessor(const std::string& dicomDirectory);
    ~DicomProcessor() = default;
    
    bool loadDicomSeries();
    ImageType::Pointer getImage() const { return m_image; }
    std::map<std::string, std::string> getMetadata() const { return m_metadata; }
    
    void printMetadata() const;
    
private:
    std::string m_dicomDirectory;
    ImageType::Pointer m_image;
    std::map<std::string, std::string> m_metadata;
    
    void extractMetadata(ReaderType::Pointer reader);
    std::string getMetaDataValue(const itk::MetaDataDictionary& dict, 
                                  const std::string& key) const;
};

#endif // DICOM_PROCESSOR_H