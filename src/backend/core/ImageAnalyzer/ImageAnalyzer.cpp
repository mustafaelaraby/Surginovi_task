#include "ImageAnalyzer.h"
#include <iostream>
#include <cmath>

ImageAnalyzer::ImageAnalyzer(ImageType::Pointer image)
    : m_image(image), m_lowerThreshold(-600), m_upperThreshold(-100) {
}

ImageAnalyzer::Statistics ImageAnalyzer::calculateStatistics() {
    Statistics stats;
    
    try {
        // Use ITK StatisticsImageFilter for efficient statistics calculation
        using StatisticsFilterType = itk::StatisticsImageFilter<ImageType>;
        StatisticsFilterType::Pointer statisticsFilter = StatisticsFilterType::New();
        statisticsFilter->SetInput(m_image);
        statisticsFilter->Update();
        
        stats.min = statisticsFilter->GetMinimum();
        stats.max = statisticsFilter->GetMaximum();
        stats.mean = statisticsFilter->GetMean();
        stats.stdDev = statisticsFilter->GetSigma();
        
        // Count lung voxels (within lung HU range)
        stats.lungVoxelCount = 0;
        
        itk::ImageRegionConstIterator<ImageType> it(m_image, 
                                                     m_image->GetLargestPossibleRegion());
        for (it.GoToBegin(); !it.IsAtEnd(); ++it) {
            short value = it.Get();
            if (value >= m_lowerThreshold && value <= m_upperThreshold) {
                stats.lungVoxelCount++;
            }
        }
        
        std::cout << "\n========== IMAGE STATISTICS ==========" << std::endl;
        std::cout << "Min HU: " << stats.min << std::endl;
        std::cout << "Max HU: " << stats.max << std::endl;
        std::cout << "Mean HU: " << stats.mean << std::endl;
        std::cout << "Std Dev HU: " << stats.stdDev << std::endl;
        std::cout << "Lung Voxel Count: " << stats.lungVoxelCount << std::endl;
        std::cout << "======================================\n" << std::endl;
        
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR: Exception in calculateStatistics: " << ex << std::endl;
    }
    
    return stats;
}

ImageAnalyzer::MaskType::Pointer ImageAnalyzer::segmentLungs() {
    std::cout << "Segmenting lungs (HU range: " << m_lowerThreshold 
              << " to " << m_upperThreshold << ")..." << std::endl;
    
    try {
        // Use binary threshold filter to segment lung tissue
        using ThresholdFilterType = itk::BinaryThresholdImageFilter<ImageType, MaskType>;
        ThresholdFilterType::Pointer thresholdFilter = ThresholdFilterType::New();
        
        thresholdFilter->SetInput(m_image);
        thresholdFilter->SetLowerThreshold(m_lowerThreshold);
        thresholdFilter->SetUpperThreshold(m_upperThreshold);
        thresholdFilter->SetInsideValue(255);  // Lung tissue = white
        thresholdFilter->SetOutsideValue(0);   // Non-lung = black
        
        thresholdFilter->Update();
        
        std::cout << "Lung segmentation completed successfully!" << std::endl;
        
        return thresholdFilter->GetOutput();
        
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR: Exception in segmentLungs: " << ex << std::endl;
        return nullptr;
    }
}