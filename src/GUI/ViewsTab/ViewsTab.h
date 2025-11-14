/**
 * @file   src/GUI/ViewsTab/ViewsTab.h
 * @brief  Displays the three 2-D PNGs and numeric results.
 * @author Mustafa Elaraby
 * @date   2025-11-12
 */

#ifndef VIEWSTAB_H
#define VIEWSTAB_H

#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include "../../App/App.h"
#include <memory>

/**
 * @class ViewsTab
 * @brief Second tab – 2-D cross-sections and textual statistics.
 */
class ViewsTab : public QWidget {
    Q_OBJECT
public:
    explicit ViewsTab(std::shared_ptr<App> app, QWidget *parent = nullptr);
    ~ViewsTab() = default;

    /** @brief Reload PNGs and recompute statistics. */
    void updateViews();

private:
    std::shared_ptr<App> m_app;

    QLabel*    m_axialLabel;
    QLabel*    m_coronalLabel;
    QLabel*    m_sagittalLabel;
    QTextEdit* m_statisticsText;

    void setupUI();
    void loadImage(QLabel* label, const std::string& imagePath);
    void updateStatistics();
};

#endif // VIEWSTAB_H