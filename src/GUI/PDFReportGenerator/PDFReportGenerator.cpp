// PDFReportGenerator.cpp - FIXED: Proper image embedding in PDF
#include "PDFReportGenerator.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QPixmap>
#include <QTextDocument>
#include <QTextCursor>
#include <QTextTable>
#include <QTextTableFormat>
#include <QTextCharFormat>
#include <QTextBlockFormat>
#include <QFont>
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
    
    QTextDocument document;
    QTextCursor cursor(&document);
    
    // Get data
    auto patientInfo = m_app->getPatientInfo();
    auto imageMetrics = m_app->getImageMetrics();
    auto volumeData = m_app->getVolumeData();
    
    // ========== HEADER ==========
    QTextBlockFormat headerFormat;
    headerFormat.setBackground(QBrush(QColor(236, 240, 241)));
    headerFormat.setTopMargin(10);
    headerFormat.setBottomMargin(10);
    headerFormat.setLeftMargin(10);
    headerFormat.setRightMargin(10);
    
    cursor.insertBlock(headerFormat);
    
    QTextCharFormat titleFormat;
    titleFormat.setFontPointSize(18);
    titleFormat.setFontWeight(QFont::Bold);
    titleFormat.setForeground(QBrush(QColor(44, 62, 80)));
    cursor.insertText("Medical Imaging Analysis Report\n", titleFormat);
    
    QTextCharFormat normalFormat;
    normalFormat.setFontPointSize(10);
    cursor.insertText("Generated: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") + "\n", normalFormat);
    cursor.insertText("Facility: Surginovi Medical Center", normalFormat);
    
    // ========== PATIENT INFORMATION ==========
    cursor.insertBlock();
    cursor.insertBlock();
    
    QTextCharFormat sectionTitleFormat;
    sectionTitleFormat.setFontPointSize(14);
    sectionTitleFormat.setFontWeight(QFont::Bold);
    sectionTitleFormat.setForeground(QBrush(QColor(52, 73, 94)));
    cursor.insertText("Patient Information\n", sectionTitleFormat);
    
    QTextTableFormat tableFormat;
    tableFormat.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
    tableFormat.setBorder(1);
    tableFormat.setCellPadding(5);
    tableFormat.setCellSpacing(0);
    tableFormat.setWidth(QTextLength(QTextLength::PercentageLength, 100));
    
    QTextTable* patientTable = cursor.insertTable(5, 2, tableFormat);
    
    QTextCharFormat headerCellFormat;
    headerCellFormat.setBackground(QBrush(QColor(52, 152, 219)));
    headerCellFormat.setForeground(QBrush(Qt::white));
    headerCellFormat.setFontWeight(QFont::Bold);
    
    patientTable->cellAt(0, 0).firstCursorPosition().insertText("Patient ID", headerCellFormat);
    patientTable->cellAt(0, 1).firstCursorPosition().insertText(QString::fromStdString(patientInfo.patientID));
    
    patientTable->cellAt(1, 0).firstCursorPosition().insertText("Patient Name", headerCellFormat);
    patientTable->cellAt(1, 1).firstCursorPosition().insertText(QString::fromStdString(patientInfo.patientName));
    
    patientTable->cellAt(2, 0).firstCursorPosition().insertText("Study Date", headerCellFormat);
    patientTable->cellAt(2, 1).firstCursorPosition().insertText(QString::fromStdString(patientInfo.studyDate));
    
    patientTable->cellAt(3, 0).firstCursorPosition().insertText("Study Time", headerCellFormat);
    patientTable->cellAt(3, 1).firstCursorPosition().insertText(QString::fromStdString(patientInfo.studyTime));
    
    patientTable->cellAt(4, 0).firstCursorPosition().insertText("Modality", headerCellFormat);
    patientTable->cellAt(4, 1).firstCursorPosition().insertText(QString::fromStdString(patientInfo.modality));
    
    cursor.movePosition(QTextCursor::End);
    
    // ========== IMAGE STATISTICS ==========
    cursor.insertBlock();
    cursor.insertBlock();
    cursor.insertText("Image Statistics (Hounsfield Units)\n", sectionTitleFormat);
    
    QTextTable* statsTable = cursor.insertTable(5, 2, tableFormat);
    
    statsTable->cellAt(0, 0).firstCursorPosition().insertText("Minimum HU", headerCellFormat);
    statsTable->cellAt(0, 1).firstCursorPosition().insertText(QString::number(imageMetrics.minHU, 'f', 2));
    
    statsTable->cellAt(1, 0).firstCursorPosition().insertText("Maximum HU", headerCellFormat);
    statsTable->cellAt(1, 1).firstCursorPosition().insertText(QString::number(imageMetrics.maxHU, 'f', 2));
    
    statsTable->cellAt(2, 0).firstCursorPosition().insertText("Mean HU", headerCellFormat);
    statsTable->cellAt(2, 1).firstCursorPosition().insertText(QString::number(imageMetrics.meanHU, 'f', 2));
    
    statsTable->cellAt(3, 0).firstCursorPosition().insertText("Standard Deviation", headerCellFormat);
    statsTable->cellAt(3, 1).firstCursorPosition().insertText(QString::number(imageMetrics.stdDevHU, 'f', 2));
    
    statsTable->cellAt(4, 0).firstCursorPosition().insertText("Lung Voxel Count", headerCellFormat);
    statsTable->cellAt(4, 1).firstCursorPosition().insertText(QString::number(imageMetrics.lungVoxelCount));
    
    cursor.movePosition(QTextCursor::End);
    
    // ========== VOLUME MEASUREMENTS ==========
    cursor.insertBlock();
    cursor.insertBlock();
    cursor.insertText("Volume Measurements\n", sectionTitleFormat);
    
    QTextTable* volumeTable = cursor.insertTable(7, 2, tableFormat);
    
    volumeTable->cellAt(0, 0).firstCursorPosition().insertText("Pixel Spacing (X × Y)", headerCellFormat);
    volumeTable->cellAt(0, 1).firstCursorPosition().insertText(
        QString::number(volumeData.pixelSpacingX, 'f', 2) + " × " + 
        QString::number(volumeData.pixelSpacingY, 'f', 2) + " mm");
    
    volumeTable->cellAt(1, 0).firstCursorPosition().insertText("Slice Thickness", headerCellFormat);
    volumeTable->cellAt(1, 1).firstCursorPosition().insertText(QString::number(volumeData.sliceThicknessMm, 'f', 2) + " mm");
    
    volumeTable->cellAt(2, 0).firstCursorPosition().insertText("Voxel Volume", headerCellFormat);
    volumeTable->cellAt(2, 1).firstCursorPosition().insertText(QString::number(volumeData.voxelVolumeCm3, 'f', 4) + " cm³");
    
    volumeTable->cellAt(3, 0).firstCursorPosition().insertText("Total Voxels", headerCellFormat);
    volumeTable->cellAt(3, 1).firstCursorPosition().insertText(QString::number(volumeData.totalVoxels));
    
    volumeTable->cellAt(4, 0).firstCursorPosition().insertText("Total Volume", headerCellFormat);
    volumeTable->cellAt(4, 1).firstCursorPosition().insertText(QString::number(volumeData.totalVolumeCm3, 'f', 2) + " cm³");
    
    volumeTable->cellAt(5, 0).firstCursorPosition().insertText("Lung Voxels", headerCellFormat);
    volumeTable->cellAt(5, 1).firstCursorPosition().insertText(QString::number(volumeData.lungVoxels));
    
    QTextCharFormat highlightFormat;
    highlightFormat.setFontWeight(QFont::Bold);
    highlightFormat.setBackground(QBrush(QColor(255, 235, 59)));
    
    volumeTable->cellAt(6, 0).firstCursorPosition().insertText("Lung Volume", headerCellFormat);
    volumeTable->cellAt(6, 1).firstCursorPosition().insertText(
        QString::number(volumeData.lungVolumeCm3, 'f', 2) + " cm³", highlightFormat);
    
    cursor.movePosition(QTextCursor::End);
    
    // ========== 2D VIEWS ==========
    cursor.insertBlock();
    cursor.insertBlock();
    cursor.insertText("2D Cross-Sectional Views\n", sectionTitleFormat);
    cursor.insertBlock();
    
    QTextCharFormat imageDescFormat;
    imageDescFormat.setFontPointSize(9);
    imageDescFormat.setFontItalic(true);
    cursor.insertText("The following images show axial, coronal, and sagittal views with lung windowing (-600 to -100 HU).\n\n", imageDescFormat);
    
    // Insert Axial View
    QTextCharFormat viewTitleFormat;
    viewTitleFormat.setFontPointSize(11);
    viewTitleFormat.setFontWeight(QFont::Bold);
    cursor.insertText("Axial View (Horizontal Slice)\n", viewTitleFormat);
    
    QPixmap axialPixmap(QString::fromStdString(m_app->getAxialImagePath()));
    if (!axialPixmap.isNull()) {
        QPixmap scaledAxial = axialPixmap.scaledToWidth(450, Qt::SmoothTransformation);
        document.addResource(QTextDocument::ImageResource, 
                           QUrl("axial.png"), 
                           scaledAxial);
        QTextImageFormat imageFormat;
        imageFormat.setName("axial.png");
        imageFormat.setWidth(scaledAxial.width());
        imageFormat.setHeight(scaledAxial.height());
        cursor.insertImage(imageFormat);
    }
    cursor.insertBlock();
    cursor.insertBlock();
    
    // Insert Coronal View
    cursor.insertText("Coronal View (Frontal Slice)\n", viewTitleFormat);
    QPixmap coronalPixmap(QString::fromStdString(m_app->getCoronalImagePath()));
    if (!coronalPixmap.isNull()) {
        QPixmap scaledCoronal = coronalPixmap.scaledToWidth(450, Qt::SmoothTransformation);
        document.addResource(QTextDocument::ImageResource, 
                           QUrl("coronal.png"), 
                           scaledCoronal);
        QTextImageFormat imageFormat;
        imageFormat.setName("coronal.png");
        imageFormat.setWidth(scaledCoronal.width());
        imageFormat.setHeight(scaledCoronal.height());
        cursor.insertImage(imageFormat);
    }
    cursor.insertBlock();
    cursor.insertBlock();
    
    // Insert Sagittal View
    cursor.insertText("Sagittal View (Side Slice)\n", viewTitleFormat);
    QPixmap sagittalPixmap(QString::fromStdString(m_app->getSagittalImagePath()));
    if (!sagittalPixmap.isNull()) {
        QPixmap scaledSagittal = sagittalPixmap.scaledToWidth(450, Qt::SmoothTransformation);
        document.addResource(QTextDocument::ImageResource, 
                           QUrl("sagittal.png"), 
                           scaledSagittal);
        QTextImageFormat imageFormat;
        imageFormat.setName("sagittal.png");
        imageFormat.setWidth(scaledSagittal.width());
        imageFormat.setHeight(scaledSagittal.height());
        cursor.insertImage(imageFormat);
    }
    cursor.insertBlock();
    cursor.insertBlock();
    
    // ========== 3D RENDERING ==========
    cursor.insertText("3D Surface Rendering\n", sectionTitleFormat);
    cursor.insertBlock();
    cursor.insertText("Three-dimensional reconstruction of segmented lung tissue:\n\n", imageDescFormat);
    
    QPixmap render3DPixmap(QString::fromStdString(m_app->get3DImagePath()));
    if (!render3DPixmap.isNull()) {
        QPixmap scaled3D = render3DPixmap.scaledToWidth(500, Qt::SmoothTransformation);
        document.addResource(QTextDocument::ImageResource, 
                           QUrl("3d.png"), 
                           scaled3D);
        QTextImageFormat imageFormat;
        imageFormat.setName("3d.png");
        imageFormat.setWidth(scaled3D.width());
        imageFormat.setHeight(scaled3D.height());
        cursor.insertImage(imageFormat);
    }
    
    // ========== CLINICAL NOTES ==========
    cursor.insertBlock();
    cursor.insertBlock();
    cursor.insertText("Clinical Notes\n", sectionTitleFormat);
    cursor.insertBlock();
    
    QTextCharFormat noteFormat;
    noteFormat.setFontPointSize(9);
    noteFormat.setFontItalic(true);
    noteFormat.setForeground(QBrush(QColor(127, 140, 141)));
    cursor.insertText("This is an automated analysis report. All measurements and visualizations should be reviewed by a qualified radiologist before making any clinical decisions.", noteFormat);
    
    // ========== FOOTER ==========
    cursor.insertBlock();
    cursor.insertBlock();
    
    QTextBlockFormat footerFormat;
    footerFormat.setAlignment(Qt::AlignCenter);
    footerFormat.setTopMargin(20);
    cursor.insertBlock(footerFormat);
    
    QTextCharFormat footerTextFormat;
    footerTextFormat.setFontPointSize(8);
    footerTextFormat.setForeground(QBrush(QColor(127, 140, 141)));
    cursor.insertText("This report was generated by Surginovi Medical Imaging Tool v1.2.0\n", footerTextFormat);
    cursor.insertText("© 2024 Surginovi Medical Center. All rights reserved.", footerTextFormat);
    
    // Print to PDF
    document.print(&printer);
}