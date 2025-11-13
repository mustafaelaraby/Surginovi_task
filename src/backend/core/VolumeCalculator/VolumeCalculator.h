#ifndef VOLUME_CALCULATOR_H
#define VOLUME_CALCULATOR_H

#include <itkImage.h>

class VolumeCalculator {
public:
    using ImageType = itk::Image<short, 3>;
    using MaskType = itk::Image<unsigned char, 3>;
    
    struct VolumeMetrics {
        double totalVolumeCm3;
        double lungVolumeCm3;
        double voxelVolumeCm3;
        double sliceThicknessMm;
        double pixelSpacingX;
        double pixelSpacingY;
        long totalVoxels;
        long lungVoxels;
    };
    
    VolumeCalculator(ImageType::Pointer image, MaskType::Pointer lungMask);
    ~VolumeCalculator() = default;
    
    VolumeMetrics calculateVolumes();
    void printVolumeMetrics(const VolumeMetrics& metrics);
    
private:
    ImageType::Pointer m_image;
    MaskType::Pointer m_lungMask;
};

#endif // VOLUME_CALCULATOR_H