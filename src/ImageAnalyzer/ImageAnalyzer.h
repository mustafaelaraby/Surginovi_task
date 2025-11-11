#ifndef IMAGE_ANALYZER_H
#define IMAGE_ANALYZER_H

#include <itkImage.h>
#include <itkImageRegionIterator.h>
#include <itkBinaryThresholdImageFilter.h>
#include <itkStatisticsImageFilter.h>

class ImageAnalyzer {
public:
    using ImageType = itk::Image<short, 3>;
    using MaskType = itk::Image<unsigned char, 3>;
    
    struct Statistics {
        double min;
        double max;
        double mean;
        double stdDev;
        long lungVoxelCount;
    };
    
    ImageAnalyzer(ImageType::Pointer image);
    ~ImageAnalyzer() = default;
    
    Statistics calculateStatistics();
    MaskType::Pointer segmentLungs();
    
    // Lung tissue HU range: -600 to -100
    void setLungThresholds(short lower = -600, short upper = -100) {
        m_lowerThreshold = lower;
        m_upperThreshold = upper;
    }
    
private:
    ImageType::Pointer m_image;
    short m_lowerThreshold;
    short m_upperThreshold;
};

#endif // IMAGE_ANALYZER_H