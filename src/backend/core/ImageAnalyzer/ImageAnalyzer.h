/**
 * @file   src/backend/core/ImageAnalyzer/ImageAnalyzer.h
 * @brief  HU statistics and simple lung segmentation.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef IMAGE_ANALYZER_H
#define IMAGE_ANALYZER_H

#include <itkImage.h>
#include <itkImageRegionIterator.h>
#include <itkBinaryThresholdImageFilter.h>
#include <itkStatisticsImageFilter.h>

/**
 * @class ImageAnalyzer
 * @brief Computes statistics and creates a binary lung mask.
 *
 * The lung range is configurable (default **-600 … -100 HU**).
 */
class ImageAnalyzer {
public:
    using ImageType = itk::Image<short, 3>;
    using MaskType  = itk::Image<unsigned char, 3>;

    /** Statistics container returned by `calculateStatistics()`. */
    struct Statistics {
        double min;
        double max;
        double mean;
        double stdDev;
        long   lungVoxelCount;
    };

    /** @brief Constructor – takes ownership of the input image pointer. */
    explicit ImageAnalyzer(ImageType::Pointer image);

    /** @brief Destructor – default. */
    ~ImageAnalyzer() = default;

    /** @brief Full HU statistics + lung-voxel count. */
    Statistics calculateStatistics();

    /** @brief Binary threshold → lung mask (255 = lung). */
    MaskType::Pointer segmentLungs();

    /**
     * @brief Change the HU window used for lung segmentation.
     * @param lower Lower threshold (default -600)
     * @param upper Upper threshold (default -100)
     */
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