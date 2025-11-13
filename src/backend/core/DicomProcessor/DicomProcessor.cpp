#include "DicomProcessor.h"
#include <iostream>
#include <itkImageFileReader.h>

DicomProcessor::DicomProcessor(const std::string& dicomDirectory)
    : m_dicomDirectory(dicomDirectory) {
}

bool DicomProcessor::loadDicomSeries() {
    try {
        // Create GDCM ImageIO for reading DICOM files
        using ImageIOType = itk::GDCMImageIO;
        ImageIOType::Pointer dicomIO = ImageIOType::New();
        
        // Get series file names
        using NamesGeneratorType = itk::GDCMSeriesFileNames;
        NamesGeneratorType::Pointer nameGenerator = NamesGeneratorType::New();
        nameGenerator->SetUseSeriesDetails(true);
        nameGenerator->SetDirectory(m_dicomDirectory);
        
        // Get the series UIDs
        using SeriesIdContainer = std::vector<std::string>;
        const SeriesIdContainer& seriesUID = nameGenerator->GetSeriesUIDs();
        
        if (seriesUID.empty()) {
            std::cerr << "ERROR: No DICOM series found in: " << m_dicomDirectory << std::endl;
            return false;
        }
        
        std::cout << "Found " << seriesUID.size() << " DICOM series" << std::endl;
        
        // Use the first series
        std::string seriesIdentifier = seriesUID[0];
        std::cout << "Loading series: " << seriesIdentifier << std::endl;
        
        using FileNamesContainer = std::vector<std::string>;
        FileNamesContainer fileNames = nameGenerator->GetFileNames(seriesIdentifier);
        
        std::cout << "Number of files in series: " << fileNames.size() << std::endl;
        
        // Create reader
        ReaderType::Pointer reader = ReaderType::New();
        reader->SetImageIO(dicomIO);
        reader->SetFileNames(fileNames);
        
        // Read the image
        std::cout << "Reading DICOM series..." << std::endl;
        reader->Update();
        
        m_image = reader->GetOutput();
        
        // Extract metadata
        extractMetadata(reader);
        
        std::cout << "DICOM series loaded successfully!" << std::endl;
        return true;
        
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR: Exception while loading DICOM series: " << ex << std::endl;
        return false;
    }
}

void DicomProcessor::extractMetadata(ReaderType::Pointer reader) {
    const itk::MetaDataDictionary& dict = reader->GetMetaDataDictionary();
    
    // Extract common DICOM tags
    m_metadata["PatientID"] = getMetaDataValue(dict, "0010|0020");
    m_metadata["PatientName"] = getMetaDataValue(dict, "0010|0010");
    m_metadata["StudyDate"] = getMetaDataValue(dict, "0008|0020");
    m_metadata["StudyTime"] = getMetaDataValue(dict, "0008|0030");
    m_metadata["Modality"] = getMetaDataValue(dict, "0008|0060");
    m_metadata["SliceThickness"] = getMetaDataValue(dict, "0018|0050");
    
    // Get image spacing and size
    ImageType::SpacingType spacing = m_image->GetSpacing();
    ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
    
    m_metadata["PixelSpacingX"] = std::to_string(spacing[0]);
    m_metadata["PixelSpacingY"] = std::to_string(spacing[1]);
    m_metadata["PixelSpacingZ"] = std::to_string(spacing[2]);
    m_metadata["ImageSizeX"] = std::to_string(size[0]);
    m_metadata["ImageSizeY"] = std::to_string(size[1]);
    m_metadata["ImageSizeZ"] = std::to_string(size[2]);
}

std::string DicomProcessor::getMetaDataValue(const itk::MetaDataDictionary& dict,
                                               const std::string& key) const {
    std::string value = "N/A";
    
    if (dict.HasKey(key)) {
        const itk::MetaDataObjectBase* entry = dict.Get(key);
        
        using MetaDataStringType = itk::MetaDataObject<std::string>;
        const MetaDataStringType* entryvalue = 
            dynamic_cast<const MetaDataStringType*>(entry);
        
        if (entryvalue) {
            value = entryvalue->GetMetaDataObjectValue();
        }
    }
    
    return value;
}

void DicomProcessor::printMetadata() const {
    std::cout << "\n========== DICOM METADATA ==========" << std::endl;
    std::cout << "Patient ID: " << m_metadata.at("PatientID") << std::endl;
    std::cout << "Patient Name: " << m_metadata.at("PatientName") << std::endl;
    std::cout << "Study Date: " << m_metadata.at("StudyDate") << std::endl;
    std::cout << "Study Time: " << m_metadata.at("StudyTime") << std::endl;
    std::cout << "Modality: " << m_metadata.at("Modality") << std::endl;
    std::cout << "Slice Thickness: " << m_metadata.at("SliceThickness") << " mm" << std::endl;
    std::cout << "Pixel Spacing: " << m_metadata.at("PixelSpacingX") << " x " 
              << m_metadata.at("PixelSpacingY") << " mm" << std::endl;
    std::cout << "Image Dimensions: " << m_metadata.at("ImageSizeX") << " x " 
              << m_metadata.at("ImageSizeY") << " x " 
              << m_metadata.at("ImageSizeZ") << std::endl;
    std::cout << "===================================\n" << std::endl;
}