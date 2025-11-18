#include "VolumeCalculator.h"
#include <itkImageRegionConstIterator.h>
#include <iostream>

VolumeCalculator::VolumeCalculator(ImageType::Pointer image, MaskType::Pointer lungMask)
    : m_image(image), m_lungMask(lungMask) {
}

VolumeCalculator::VolumeMetrics VolumeCalculator::calculateVolumes() {
    VolumeMetrics metrics;
    
    try {
        // Get image spacing (in mm)
        ImageType::SpacingType spacing = m_image->GetSpacing();
        metrics.pixelSpacingX = spacing[0];
        metrics.pixelSpacingY = spacing[1];
        metrics.sliceThicknessMm = spacing[2];
        
        // Calculate voxel volume in mm³
        double voxelVolumeMm3 = spacing[0] * spacing[1] * spacing[2];
        // Convert to cm³ (1 cm³ = 1000 mm³)
        metrics.voxelVolumeCm3 = voxelVolumeMm3 / 1000.0;
        
        // Get image size
        ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
        metrics.totalVoxels = size[0] * size[1] * size[2];
        
        // Calculate total volume
        metrics.totalVolumeCm3 = metrics.totalVoxels * metrics.voxelVolumeCm3;
        
        // Count lung voxels from mask
        metrics.lungVoxels = 0;
        
        if (m_lungMask) {
            itk::ImageRegionConstIterator<MaskType> it(m_lungMask, 
                                                        m_lungMask->GetLargestPossibleRegion());
            for (it.GoToBegin(); !it.IsAtEnd(); ++it) {
                if (it.Get() > 0) {
                    metrics.lungVoxels++;
                }
            }
            
            // Calculate lung volume
            metrics.lungVolumeCm3 = metrics.lungVoxels * metrics.voxelVolumeCm3;
        } else {
            metrics.lungVolumeCm3 = 0.0;
            std::cerr << "WARNING: No lung mask provided for volume calculation" << std::endl;
        }
        
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR: Exception in calculateVolumes: " << ex << std::endl;
    }
    
    return metrics;
}

void VolumeCalculator::printVolumeMetrics(const VolumeMetrics& metrics) {
    std::cout << "\n========== VOLUME METRICS ==========" << std::endl;
    std::cout << "Pixel Spacing: " << metrics.pixelSpacingX << " x " 
              << metrics.pixelSpacingY << " mm" << std::endl;
    std::cout << "Slice Thickness: " << metrics.sliceThicknessMm << " mm" << std::endl;
    std::cout << "Voxel Volume: " << metrics.voxelVolumeCm3 << " cm³" << std::endl;
    std::cout << "Total Voxels: " << metrics.totalVoxels << std::endl;
    std::cout << "Total Volume: " << metrics.totalVolumeCm3 << " cm³" << std::endl;
    std::cout << "Lung Voxels: " << metrics.lungVoxels << std::endl;
    std::cout << "Lung Volume: " << metrics.lungVolumeCm3 << " cm³" << std::endl;
    std::cout << "====================================\n" << std::endl;
}