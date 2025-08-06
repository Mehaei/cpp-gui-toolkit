/*
 * @Author: 胖胖很瘦
 * @Date: 2025-08-06 11:36:33
 * @LastEditors: 胖胖很瘦
 * @LastEditTime: 2025-08-06 17:09:40
 */
#pragma once

#include <QMainWindow>
#include <QTreeWidget>
#include <QStackedWidget>
#include <QWidget>

class Md5Widget;
class UuidWidget;
class TimestampWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private:
    void setupUI();
    void setupConnections();
    void addToolPage(const QString& group, const QString& name, QWidget* page);
    void handleMenuItemClicked(QTreeWidgetItem* item, int column);

    // UI 组件
    QWidget* m_centralWidget;
    QTreeWidget* m_menuTree;
    QStackedWidget* m_stackWidget;

    // 工具页面
    Md5Widget* m_md5Widget;
    UuidWidget* m_uuidWidget;
    TimestampWidget* m_timestampWidget;

    // 工具项与页面索引映射
    QMap<QTreeWidgetItem*, int> m_itemToPageIndex;
}; 