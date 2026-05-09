#pragma once
#include <QString>

namespace Styles {

inline QString appStyle() {
    return R"(
QMainWindow, QDialog {
    background-color: #0f1117;
    color: #e2e8f0;
}
QWidget {
    background-color: #0f1117;
    color: #e2e8f0;
    font-family: 'Segoe UI', sans-serif;
    font-size: 13px;
}
/* Sidebar */
#sidebar {
    background-color: #1a1f2e;
    border-right: 1px solid #2d3748;
}
#sidebarBtn {
    background-color: transparent;
    color: #94a3b8;
    border: none;
    text-align: left;
    padding: 12px 20px;
    font-size: 13px;
    font-weight: 500;
    border-radius: 0px;
}
#sidebarBtn:hover {
    background-color: #252d3d;
    color: #f8fafc;
}
#sidebarBtn:checked {
    background-color: #1e40af;
    color: #ffffff;
    border-left: 3px solid #60a5fa;
}
#logoLabel {
    color: #60a5fa;
    font-size: 18px;
    font-weight: bold;
    padding: 20px;
    background-color: #1a1f2e;
    border-bottom: 1px solid #2d3748;
}
#userLabel {
    color: #94a3b8;
    font-size: 11px;
    padding: 8px 20px;
    background-color: #1a1f2e;
    border-top: 1px solid #2d3748;
}
/* Cards */
#card {
    background-color: #1a1f2e;
    border: 1px solid #2d3748;
    border-radius: 12px;
    padding: 20px;
}
#statCard {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
        stop:0 #1a1f2e, stop:1 #252d3d);
    border: 1px solid #2d3748;
    border-radius: 12px;
    padding: 20px;
}
#statValue {
    font-size: 28px;
    font-weight: bold;
    color: #60a5fa;
}
#statLabel {
    font-size: 12px;
    color: #64748b;
    font-weight: 500;
}
#pageTitle {
    font-size: 22px;
    font-weight: bold;
    color: #f1f5f9;
    padding: 0px 0px 16px 0px;
}
/* Buttons */
QPushButton {
    background-color: #1e40af;
    color: white;
    border: none;
    padding: 8px 18px;
    border-radius: 8px;
    font-weight: 600;
    font-size: 13px;
}
QPushButton:hover   { background-color: #2563eb; }
QPushButton:pressed { background-color: #1d4ed8; }
QPushButton:disabled{ background-color: #374151; color: #6b7280; }
#dangerBtn {
    background-color: #991b1b;
    color: white;
}
#dangerBtn:hover { background-color: #dc2626; }
#successBtn {
    background-color: #065f46;
    color: white;
}
#successBtn:hover { background-color: #059669; }
#warningBtn {
    background-color: #92400e;
    color: white;
}
#warningBtn:hover { background-color: #d97706; }
#ghostBtn {
    background-color: transparent;
    color: #94a3b8;
    border: 1px solid #374151;
}
#ghostBtn:hover { background-color: #1e293b; color: #f1f5f9; }
/* Inputs */
QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QTextEdit {
    background-color: #1e293b;
    color: #e2e8f0;
    border: 1px solid #334155;
    border-radius: 8px;
    padding: 8px 12px;
    font-size: 13px;
    selection-background-color: #1e40af;
}
QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus {
    border: 1px solid #60a5fa;
}
QComboBox::drop-down {
    border: none;
    width: 24px;
}
QComboBox::down-arrow { image: none; }
QComboBox QAbstractItemView {
    background-color: #1e293b;
    border: 1px solid #334155;
    selection-background-color: #1e40af;
    color: #e2e8f0;
}
/* Tables */
QTableWidget {
    background-color: #1a1f2e;
    border: 1px solid #2d3748;
    border-radius: 8px;
    gridline-color: #2d3748;
    color: #e2e8f0;
    alternate-background-color: #151a27;
}
QTableWidget::item {
    padding: 8px;
    border: none;
}
QTableWidget::item:selected {
    background-color: #1e3a5f;
    color: #f1f5f9;
}
QHeaderView::section {
    background-color: #252d3d;
    color: #94a3b8;
    font-weight: 600;
    font-size: 12px;
    padding: 10px 8px;
    border: none;
    border-right: 1px solid #2d3748;
    border-bottom: 1px solid #2d3748;
}
QScrollBar:vertical {
    background: #1a1f2e;
    width: 8px;
    border-radius: 4px;
}
QScrollBar::handle:vertical {
    background: #374151;
    border-radius: 4px;
    min-height: 30px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }
/* Labels */
QLabel { background: transparent; color: #e2e8f0; }
/* Status badges */
#badgePending    { color: #fbbf24; background:#451a03; border-radius:4px; padding:2px 8px; }
#badgePreparing  { color: #60a5fa; background:#1e3a5f; border-radius:4px; padding:2px 8px; }
#badgeReady      { color: #34d399; background:#064e3b; border-radius:4px; padding:2px 8px; }
#badgeDelivered  { color: #9ca3af; background:#1f2937; border-radius:4px; padding:2px 8px; }
#badgeCancelled  { color: #f87171; background:#450a0a; border-radius:4px; padding:2px 8px; }
/* GroupBox */
QGroupBox {
    border: 1px solid #2d3748;
    border-radius: 8px;
    margin-top: 12px;
    padding-top: 12px;
    font-weight: 600;
    color: #94a3b8;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 12px;
    padding: 0 6px;
}
/* Splitter */
QSplitter::handle { background-color: #2d3748; width: 1px; }
/* Login specific */
#loginCard {
    background-color: #1a1f2e;
    border: 1px solid #2d3748;
    border-radius: 16px;
    padding: 40px;
}
#loginTitle {
    font-size: 26px;
    font-weight: bold;
    color: #60a5fa;
}
#loginSubtitle {
    font-size: 13px;
    color: #64748b;
}
#loginInput {
    background-color: #0f1117;
    border: 1px solid #334155;
    border-radius: 8px;
    padding: 10px 14px;
    font-size: 14px;
    color: #e2e8f0;
    min-height: 20px;
}
#loginInput:focus { border-color: #60a5fa; }
#loginBtn {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
        stop:0 #1e40af, stop:1 #2563eb);
    color: white;
    border: none;
    border-radius: 8px;
    padding: 12px;
    font-size: 15px;
    font-weight: bold;
}
#loginBtn:hover { background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #2563eb,stop:1 #3b82f6); }
#errorLabel { color: #f87171; font-size: 12px; }
/* Divider line */
#hLine { background: #2d3748; max-height: 1px; }
    )";
}

} // namespace Styles
