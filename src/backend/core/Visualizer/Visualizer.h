/**
 * @file   src/backend/core/Visualizer/Visualizer.h
 * @brief  Generates 2-D PNG slices and 3-D surface renderings.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <itkImage.h>
#include <vtkSmartPointer.h>
#include <vtkImageData.h>
#include <vtkRenderWindow.h>
#include <string>

/**
 * @class Visualizer
 * @brief ITK → VTK pipeline for 2-D & 3-D visualisation.
 *
 * All heavy VTK work is performed **off-screen** when saving PNGs.
 */
class Visualizer {
public:
    using ImageType = itk::Image<short, 3>;
    using MaskType  = itk::Image<unsigned char, 3>;

    /** @brief Constructor – receives already-loaded image + mask. */
    Visualizer(ImageType::Pointer image, MaskType::Pointer lungMask);
    ~Visualizer() = default;

    /** @brief Saves axial / coronal / sagittal middle slices. */
    void generate2DViews(const std::string& outputPrefix);

    /** @brief Launches an interactive VTK window (blocking). */
    void generate3DRendering();

    /** @brief Off-screen render → PNG (used by the backend). */
    void save3DRenderingToPNG(const std::string& filename);

    /** @brief Change lung window for 2-D PNGs. */
    void setLungWindow(double minHU = -600, double maxHU = -100) {
        m_windowMin = minHU; m_windowMax =  maxHU;
    }

private:
    ImageType::Pointer m_image;
    MaskType::Pointer  m_lungMask;
    double m_windowMin, m_windowMax;

    /** @brief Robust middle-slice extraction (any orientation). */
    void saveMiddleSlice(const std::string& filename, int fixedDimension);

    void saveAxialView(const std::string& filename);
    void saveCoronalView(const std::string& filename);
    void saveSagittalView(const std::string& filename);

    /** @brief Windowing + write PNG (ITK). */
    void saveSliceWithWindowing(const std::string& filename,
                                itk::Image<short, 2>::Pointer inputImage);

    /** @brief Full VTK surface pipeline (interactive or off-screen). */
    void create3DSurface(vtkSmartPointer<vtkRenderWindow> renderWindow,
                         const std::string& saveFilename = "");

    /** @brief ITK → VTK image copy (manual buffer copy). */
    vtkSmartPointer<vtkImageData> convertITKtoVTK(MaskType::Pointer itkImage);
};

#endif // VISUALIZER_H