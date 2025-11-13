// PDFReportGenerator.cpp
#include "PDFReportGenerator.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QPixmap>
#include <sstream>
#include <iomanip>

PDFReportGenerator::PDFReportGenerator(std::shared_ptr<App> app)
    : m_app(app) {}

void PDFReportGenerator::generateReport(const std::string& outputPath) {
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(QString::fromStdString(outputPath));
    printer.setPageSize(QPageSize::A4);
    printer.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);
    
    QString htmlContent = generateHTMLReport();
    
    QTextDocument document;
    document.setHtml(htmlContent);
    document.print(&printer);
}

QString PDFReportGenerator::generateHTMLReport() {
    auto patientInfo = m_app->getPatientInfo();
    auto imageMetrics = m_app->getImageMetrics();
    auto volumeData = m_app->getVolumeData();
    
    std::ostringstream html;
    
    html << "<!DOCTYPE html><html><head><style>";
    html << "body { font-family: Arial, sans-serif; margin: 20px; }";
    html << "h1 { color: #2c3e50; border-bottom: 3px solid #3498db; padding-bottom: 10px; }";
    html << "h2 { color: #34495e; margin-top: 30px; border-bottom: 2px solid #95a5a6; padding-bottom: 5px; }";
    html << "table { width: 100%; border-collapse: collapse; margin: 15px 0; }";
    html << "th, td { padding: 10px; text-align: left; border: 1px solid #ddd; }";
    html << "th { background-color: #3498db; color: white; }";
    html << "tr:nth-child(even) { background-color: #f2f2f2; }";
    html << ".header { background-color: #ecf0f1; padding: 15px; border-radius: 5px; margin-bottom: 20px; }";
    html << ".footer { margin-top: 30px; text-align: center; font-size: 10pt; color: #7f8c8d; }";
    html << "img { max-width: 100%; height: auto; margin: 10px 0; }";
    html << "</style></head><body>";
    
    // Header
    html << "<div class='header'>";
    html << "<h1>Medical Imaging Analysis Report</h1>";
    html << "<p><strong>Generated:</strong> " 
         << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss").toStdString() << "</p>";
    html << "<p><strong>Facility:</strong> Surginovi Medical Center</p>";
    html << "</div>";
    
    // Patient Information
    html << "<h2>Patient Information</h2>";
    html << "<table>";
    html << "<tr><th>Field</th><th>Value</th></tr>";
    html << "<tr><td>Patient ID</td><td>" << patientInfo.patientID << "</td></tr>";
    html << "<tr><td>Patient Name</td><td>" << patientInfo.patientName << "</td></tr>";
    html << "<tr><td>Study Date</td><td>" << patientInfo.studyDate << "</td></tr>";
    html << "<tr><td>Study Time</td><td>" << patientInfo.studyTime << "</td></tr>";
    html << "<tr><td>Modality</td><td>" << patientInfo.modality << "</td></tr>";
    html << "</table>";
    
    // Image Statistics
    html << "<h2>Image Statistics (Hounsfield Units)</h2>";
    html << "<table>";
    html << "<tr><th>Metric</th><th>Value</th></tr>";
    html << std::fixed << std::setprecision(2);
    html << "<tr><td>Minimum HU</td><td>" << imageMetrics.minHU << "</td></tr>";
    html << "<tr><td>Maximum HU</td><td>" << imageMetrics.maxHU << "</td></tr>";
    html << "<tr><td>Mean HU</td><td>" << imageMetrics.meanHU << "</td></tr>";
    html << "<tr><td>Standard Deviation</td><td>" << imageMetrics.stdDevHU << "</td></tr>";
    html << "<tr><td>Lung Voxel Count</td><td>" << imageMetrics.lungVoxelCount << "</td></tr>";
    html << "</table>";
    
    // Volume Metrics
    html << "<h2>Volume Measurements</h2>";
    html << "<table>";
    html << "<tr><th>Metric</th><th>Value</th></tr>";
    html << "<tr><td>Pixel Spacing (X × Y)</td><td>" 
         << volumeData.pixelSpacingX << " × " << volumeData.pixelSpacingY << " mm</td></tr>";
    html << "<tr><td>Slice Thickness</td><td>" 
         << volumeData.sliceThicknessMm << " mm</td></tr>";
    html << "<tr><td>Voxel Volume</td><td>" 
         << volumeData.voxelVolumeCm3 << " cm³</td></tr>";
    html << "<tr><td>Total Voxels</td><td>" << volumeData.totalVoxels << "</td></tr>";
    html << "<tr><td>Total Volume</td><td>" 
         << volumeData.totalVolumeCm3 << " cm³</td></tr>";
    html << "<tr><td>Lung Voxels</td><td>" << volumeData.lungVoxels << "</td></tr>";
    html << "<tr><td><strong>Lung Volume</strong></td><td><strong>" 
         << volumeData.lungVolumeCm3 << " cm³</strong></td></tr>";
    html << "</table>";
    
    // 2D Views Section
    html << "<h2>2D Cross-Sectional Views</h2>";
    html << "<p>The following images show axial, coronal, and sagittal views "
         << "with lung windowing (-600 to -100 HU) applied for optimal lung tissue visualization.</p>";
    
    // Add image placeholders (actual images will be embedded separately in production)
    html << "<h3>Axial View (Horizontal Slice)</h3>";
    html << "<img src='file:///" << m_app->getAxialImagePath() << "' />";
    
    html << "<h3>Coronal View (Frontal Slice)</h3>";
    html << "<img src='file:///" << m_app->getCoronalImagePath() << "' />";
    
    html << "<h3>Sagittal View (Side Slice)</h3>";
    html << "<img src='file:///" << m_app->getSagittalImagePath() << "' />";
    
    // 3D Rendering
    html << "<h2>3D Surface Rendering</h2>";
    html << "<p>Three-dimensional reconstruction of segmented lung tissue:</p>";
    html << "<img src='file:///" << m_app->get3DImagePath() << "' />";
    
    // Clinical Notes Section
    html << "<h2>Clinical Notes</h2>";
    html << "<p><em>This is an automated analysis report. "
         << "All measurements and visualizations should be reviewed by a qualified radiologist "
         << "before making any clinical decisions.</em></p>";
    
    // Footer
    html << "<div class='footer'>";
    html << "<p>This report was generated by Surginovi Medical Imaging Tool v1.2.0</p>";
    html << "<p>© 2024 Surginovi Medical Center. All rights reserved.</p>";
    html << "</div>";
    
    html << "</body></html>";
    
    return QString::fromStdString(html.str());
}
