// PDFReportGenerator.h
#ifndef PDF_REPORT_GENERATOR_H
#define PDF_REPORT_GENERATOR_H

#include "../../App/App.h"
#include <QPrinter>
#include <QPainter>
#include <QTextDocument>
#include <memory>
#include <string>

class PDFReportGenerator {
public:
    explicit PDFReportGenerator(std::shared_ptr<App> app);
    ~PDFReportGenerator() = default;

    void generateReport(const std::string& outputPath);

private:
    std::shared_ptr<App> m_app;
    
    QString generateHTMLReport();
    void addImage(QPainter& painter, const QString& imagePath, 
                  int x, int y, int width, int height);
};

#endif // PDF_REPORT_GENERATOR_H