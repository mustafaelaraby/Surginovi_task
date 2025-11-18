/**
 * @file   src/App/App.h
 * @brief  Bridge between backend and GUI – high-level application controller.
 * @author Your Name
 * @date   2025-11-12
 */

#ifndef APP_H
#define APP_H

#include "../backend/IBackend/IBackend.h"
#include <memory>
#include <string>

/**
 * @class App
 * @brief Central façade that the Qt GUI uses to drive the whole pipeline.
 *
 * The class owns a concrete `IBackend` implementation (currently `MedicalEngine`).
 * All heavy processing is performed **asynchronously** from the GUI thread.
 *
 * @see IBackend
 */
class App {
public:
    /**
     * @brief Constructs the application with a concrete backend.
     * @param backend Unique-pointer to the backend implementation.
     */
    explicit App(std::unique_ptr<IBackend> backend);

    /** @brief Destructor – default. */
    ~App() = default;

    // --------------------------------------------------------------------
    // Backend operations
    // --------------------------------------------------------------------
    /**
     * @brief Loads a DICOM series from the given folder.
     * @param dicomDirectory Path to folder containing a single series.
     * @return `true` on success, `false` otherwise.
     * @pre `dicomDirectory` must exist and contain a valid series.
     * @post `isDataLoaded()` returns the result.
     */
    bool loadDicomData(const std::string& dicomDirectory);

    /**
     * @brief Executes the full processing pipeline and writes outputs.
     * @param outputDirectory Folder where PNGs and intermediate files are saved.
     * @return `true` on success.
     */
    bool processData(const std::string& outputDirectory);

    // --------------------------------------------------------------------
    // Getters for the GUI
    // --------------------------------------------------------------------
    /** @brief Patient meta-information extracted from DICOM tags. */
    IBackend::PatientInfo getPatientInfo() const;

    /** @brief HU statistics of the whole volume. */
    IBackend::ImageMetrics getImageMetrics() const;

    /** @brief Volume measurements (total & lung). */
    IBackend::VolumeData getVolumeData() const;

    /** @brief Last error message (empty if none). */
    std::string getLastError() const;

    /** @brief Returns `true` after a successful `loadDicomData`. */
    bool isDataLoaded() const;

    // --------------------------------------------------------------------
    // Output file paths (fixed naming convention)
    // --------------------------------------------------------------------
    std::string getAxialImagePath()   const; ///< `output_axial.png`
    std::string getCoronalImagePath() const; ///< `output_coronal.png`
    std::string getSagittalImagePath()const; ///< `output_sagittal.png`
    std::string get3DImagePath()      const; ///< `output_3d_lungs.png`
    std::string getOutputDirectory()  const;

    // --------------------------------------------------------------------
    // Direct ITK pointer access – used only by 3-D rendering tab
    // --------------------------------------------------------------------
    /** @brief Raw 3-D short image (ITK). */
    IBackend::ImageType::Pointer getImage() const { return m_backend->getImage(); }

    /** @brief Binary lung mask (ITK). */
    IBackend::MaskType::Pointer getLungMask() const { return m_backend->getLungMask(); }

private:
    std::unique_ptr<IBackend> m_backend;   ///< Concrete processing engine
    std::string               m_lastError; ///< Human-readable error
    std::string               m_outputDirectory; ///< Where files are written
};

#endif // APP_H