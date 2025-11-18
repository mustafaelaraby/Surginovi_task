/**
 * @file   src/GUI/PDFReportGenerator/PDFReportGenerator.h
 * @brief  Generates a clinical PDF report from analysis results.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef PDF_REPORT_GENERATOR_H
#define PDF_REPORT_GENERATOR_H

#include "../../App/App.h"
#include <QPrinter>
#include <QPainter>
#include <QTextDocument>
#include <memory>
#include <string>

/**
 * @class PDFReportGenerator
 * @brief Creates a patient-ready PDF report with images and measurements.
 *
 * The class pulls data from the `App` bridge and renders a multi-page PDF
 * using Qt's `QTextDocument` → `QPrinter` pipeline. Images are embedded
 * directly or referenced from disk.
 */
class PDFReportGenerator {
public:
    /**
     * @brief Constructor – stores reference to the application data.
     * @param app Shared pointer to App containing analysis results.
     */
    explicit PDFReportGenerator(std::shared_ptr<App> app);

    /** @brief Destructor – default. */
    ~PDFReportGenerator() = default;

    /**
     * @brief Generates the full PDF report.
     * @param outputPath Full file path ending in `.pdf`.
     * @throw std::runtime_error if file cannot be written or rendering fails.
     */
    void generateReport(const std::string& outputPath);

private:
    std::shared_ptr<App> m_app;    ///< Application bridge with analysis data

    /**
     * @brief Builds the complete HTML content for the report.
     * @return QString with valid HTML5 including embedded or referenced images.
     */
    QString generateHTMLReport();

    /**
     * @brief Draws an image onto the PDF page at specified coordinates.
     * @param painter Active QPainter bound to QPrinter
     * @param imagePath Path to image file (PNG format recommended)
     * @param x X-position in PDF points (1/72 inch)
     * @param y Y-position in PDF points
     * @param width Width in PDF points
     * @param height Height in PDF points
     */
    void addImage(QPainter& painter,
                  const QString& imagePath,
                  int x, int y,
                  int width, int height);
};

#endif // PDF_REPORT_GENERATOR_H