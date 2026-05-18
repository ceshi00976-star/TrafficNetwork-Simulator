#include "mywidget.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // ==========================================
    // 终极 QSS 注入法：直接将样式写成 C++ 字符串
    // 这样绝对不会出现找不到文件的问题！
    // ==========================================
    QString qss = R"(
        QWidget {
            background-color: #1e1e24;
            color: #e0e0e0;
            font-family: "Microsoft YaHei", "Segoe UI", sans-serif;
        }
        QPushButton {
            background-color: #2a9d8f;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 10px 20px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #248277;
        }
        QPushButton:pressed {
            background-color: #1b635a;
            padding-top: 12px;
            padding-bottom: 8px;
        }
        QTableWidget {
            background-color: #2b2b36;
            alternate-background-color: #32323e;
            color: #ffffff;
            gridline-color: #4a4a5a;
            border: 1px solid #4a4a5a;
            border-radius: 8px;
            selection-background-color: #e9c46a;
            selection-color: #1e1e24;
        }
        QHeaderView::section {
            background-color: #264653;
            color: white;
            font-weight: bold;
            padding: 6px;
            border: none;
            border-right: 1px solid #4a4a5a;
            border-bottom: 1px solid #4a4a5a;
        }
        QTableCornerButton::section {
            background-color: #264653;
        }
    )";

    // 给整个软件穿上皮肤
    a.setStyleSheet(qss);

    myWidget w;
    w.show();
    return a.exec();
}