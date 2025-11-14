/**
 * @file   src/backend/core/VolumeCalculator/VolumeCalculator.h
 * @brief  Physical volume calculations from image spacing and mask.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef VOLUME_CALCULATOR_H
#define VOLUME_CALCULATOR_H

#include <itkImage.h>

/**
 * @class VolumeCalculator
 * @brief Computes total volume and lung volume in **cm³**.
 */
class VolumeCalculator {
public:
    using ImageType = itk::Image<short, 3>;
    using MaskType  = itk::Image<unsigned char, 3>;

    /** Container returned by `calculateVolumes()`. */
    struct VolumeMetrics {
        double totalVolumeCm3;
        double lungVolumeCm3;
        double voxelVolumeCm3;
        double sliceThicknessMm;
        double pixelSpacingX;
        double pixelSpacingY;
        long   totalVoxels;
        long   lungVoxels;
    };

    /** @brief Constructor – receives image and optional mask. */
    VolumeCalculator(ImageType::Pointer image, MaskType::Pointer lungMask);
    ~VolumeCalculator() = default;

    /** @brief Full volume computation. */
    VolumeMetrics calculateVolumes();

    /** @brief Pretty-print to `std::cout`. */
    void printVolumeMetrics(const VolumeMetrics& metrics);

private:
    ImageType::Pointer m_image;
    MaskType::Pointer  m_lungMask;
};

#endif // VOLUME_CALCULATOR_H