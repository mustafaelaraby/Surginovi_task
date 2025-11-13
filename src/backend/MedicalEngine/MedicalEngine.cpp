// MedicalEngine.cpp
#include "MedicalEngine.h"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

MedicalEngine::MedicalEngine() : m_dataLoaded(false) {}

bool MedicalEngine::loadDicomSeries(const std::string& dicomDirectory) {
    try {
        m_processor = std::make_unique<DicomProcessor>(dicomDirectory);
        
        if (!m_processor->loadDicomSeries()) {
            return false;
        }

        m_image = m_processor->getImage();
        m_dataLoaded = true;
        extractPatientInfo();
        
        return true;
    } catch (const std::exception& ex) {
        std::cerr << "Error loading DICOM: " << ex.what() << std::endl;
        m_dataLoaded = false;
        return false;
    }
}

IBackend::ProcessingResult MedicalEngine::processAndGenerateOutputs(const std::string& outputDirectory) {
    ProcessingResult result;
    result.success = false;

    if (!m_dataLoaded) {
        result.errorMessage = "No DICOM data loaded";
        return result;
    }

    try {
        // Create output directory
        fs::create_directories(outputDirectory);
        result.outputDirectory = outputDirectory;

        // Perform analysis
        performImageAnalysis();
        calculateVolumes();
        generateVisualizations(outputDirectory);

        // Fill result
        result.success = true;
        result.patientInfo = m_patientInfo;
        result.imageMetrics = m_imageMetrics;
        result.volumeData = m_volumeData;

    } catch (const std::exception& ex) {
        result.errorMessage = std::string("Processing error: ") + ex.what();
        std::cerr << result.errorMessage << std::endl;
    }

    return result;
}

void MedicalEngine::extractPatientInfo() {
    auto metadata = m_processor->getMetadata();
    m_patientInfo.patientID = metadata.at("PatientID");
    m_patientInfo.patientName = metadata.at("PatientName");
    m_patientInfo.studyDate = metadata.at("StudyDate");
    m_patientInfo.studyTime = metadata.at("StudyTime");
    m_patientInfo.modality = metadata.at("Modality");
}

void MedicalEngine::performImageAnalysis() {
    ImageAnalyzer analyzer(m_image);
    auto stats = analyzer.calculateStatistics();
    
    m_imageMetrics.minHU = stats.min;
    m_imageMetrics.maxHU = stats.max;
    m_imageMetrics.meanHU = stats.mean;
    m_imageMetrics.stdDevHU = stats.stdDev;
    m_imageMetrics.lungVoxelCount = stats.lungVoxelCount;

    m_lungMask = analyzer.segmentLungs();
}

void MedicalEngine::calculateVolumes() {
    VolumeCalculator volumeCalc(m_image, m_lungMask);
    auto metrics = volumeCalc.calculateVolumes();
    
    m_volumeData.totalVolumeCm3 = metrics.totalVolumeCm3;
    m_volumeData.lungVolumeCm3 = metrics.lungVolumeCm3;
    m_volumeData.voxelVolumeCm3 = metrics.voxelVolumeCm3;
    m_volumeData.sliceThicknessMm = metrics.sliceThicknessMm;
    m_volumeData.pixelSpacingX = metrics.pixelSpacingX;
    m_volumeData.pixelSpacingY = metrics.pixelSpacingY;
    m_volumeData.totalVoxels = metrics.totalVoxels;
    m_volumeData.lungVoxels = metrics.lungVoxels;
}

void MedicalEngine::generateVisualizations(const std::string& outputDir) {
    Visualizer visualizer(m_image, m_lungMask);
    
    std::string prefix = outputDir + "/output";
    visualizer.generate2DViews(prefix);
    visualizer.save3DRenderingToPNG(outputDir + "/output_3d_lungs.png");
}

IBackend::PatientInfo MedicalEngine::getPatientInfo() const {
    return m_patientInfo;
}

IBackend::ImageMetrics MedicalEngine::getImageMetrics() const {
    return m_imageMetrics;
}

IBackend::VolumeData MedicalEngine::getVolumeData() const {
    return m_volumeData;
}

bool MedicalEngine::isDataLoaded() const {
    return m_dataLoaded;
}