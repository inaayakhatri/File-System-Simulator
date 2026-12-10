#include "MainWindow.h"
#include "Folder.h"
#include "File.h"

#include <QAction>
#include <QApplication>
#include <QCloseEvent>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollBar>
#include <QSplitter>
#include <QStackedWidget>
#include <QStatusBar>
#include <QStyleFactory>
#include <QTableWidget>
#include <QToolBar>
#include <QToolButton>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QVBoxLayout>

#include <iostream>
#include <sstream>

namespace
{
const int FolderPointerRole = Qt::UserRole;      // set only on folder items
const int NodePointerRole = Qt::UserRole + 1;    // set on every tree item
const int SortKeyRole = Qt::UserRole + 2;        // used by the contents table

// ---------- palette ----------------------------------------------------------
const QColor Plum("#5a3d5c");
const QColor Muted("#a88ba3");
const QColor Rose("#f27ba6");
const QColor RoseDeep("#d9578a");
const QColor Lavender("#9c86d9");
const QColor MintDeep("#3f9e7c");
const QColor Coral("#e25c7b");
const QColor Amber("#c98a2b");
const QColor Butter("#ffd877");
const QColor Sky("#9fd3f2");
const QColor Pink("#ffadc9");
const QColor Blush("#ff8fb3");

// ---------- hand-drawn icons (no image files needed) -------------------------

void drawFace(QPainter &p, QPointF c, qreal scale = 1.0)
{
    p.save();
    p.setPen(Qt::NoPen);
    p.setBrush(Plum);
    p.drawEllipse(c + QPointF(-7 * scale, -2 * scale), 2.6 * scale, 2.9 * scale);
    p.drawEllipse(c + QPointF(7 * scale, -2 * scale), 2.6 * scale, 2.9 * scale);

    QColor blush = Blush;
    blush.setAlpha(150);
    p.setBrush(blush);
    p.drawEllipse(c + QPointF(-12.5 * scale, 4 * scale), 3.6 * scale, 2.2 * scale);
    p.drawEllipse(c + QPointF(12.5 * scale, 4 * scale), 3.6 * scale, 2.2 * scale);

    QPainterPath smile;
    smile.moveTo(c + QPointF(-3.5 * scale, 2.5 * scale));
    smile.quadTo(c + QPointF(0, 7 * scale), c + QPointF(3.5 * scale, 2.5 * scale));
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Plum, 2.0 * scale, Qt::SolidLine, Qt::RoundCap));
    p.drawPath(smile);
    p.restore();
}

void drawPlusBadge(QPainter &p)
{
    p.save();
    p.setPen(QPen(Qt::white, 3));
    p.setBrush(MintDeep);
    p.drawEllipse(QPointF(50, 50), 12, 12);
    p.setPen(QPen(Qt::white, 3.4, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(50, 44), QPointF(50, 56));
    p.drawLine(QPointF(44, 50), QPointF(56, 50));
    p.restore();
}

QPixmap folderPixmap(const QColor &body, int px, bool plus = false)
{
    QPixmap pm(px, px);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(px / 64.0, px / 64.0);

    const QColor outline = body.darker(140);
    QPainterPath tab;
    tab.addRoundedRect(QRectF(6, 10, 24, 16), 5, 5);
    p.setPen(QPen(outline, 2.2));
    p.setBrush(body.darker(108));
    p.drawPath(tab);

    QPainterPath bodyPath;
    bodyPath.addRoundedRect(QRectF(4, 17, 56, 40), 10, 10);
    p.setBrush(body);
    p.drawPath(bodyPath);

    drawFace(p, QPointF(32, 37));
    if (plus)
        drawPlusBadge(p);
    return pm;
}

QPixmap filePixmap(const QColor &body, int px, bool plus = false)
{
    QPixmap pm(px, px);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(px / 64.0, px / 64.0);

    const QColor outline = body.darker(140);
    QPainterPath page;
    page.moveTo(18, 5);
    page.lineTo(40, 5);
    page.lineTo(54, 19);
    page.lineTo(54, 51);
    page.quadTo(54, 59, 46, 59);
    page.lineTo(18, 59);
    page.quadTo(10, 59, 10, 51);
    page.lineTo(10, 13);
    page.quadTo(10, 5, 18, 5);
    p.setPen(QPen(outline, 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(body);
    p.drawPath(page);

    QPainterPath fold;
    fold.moveTo(40, 5);
    fold.lineTo(40, 15);
    fold.quadTo(40, 19, 44, 19);
    fold.lineTo(54, 19);
    p.setBrush(body.lighter(125));
    p.drawPath(fold);

    drawFace(p, QPointF(32, 38), 0.9);
    if (plus)
        drawPlusBadge(p);
    return pm;
}

QIcon folderIcon(const QColor &body = Butter, bool plus = false)
{
    QIcon icon;
    icon.addPixmap(folderPixmap(body, 32, plus));
    icon.addPixmap(folderPixmap(body, 64, plus));
    return icon;
}

QIcon fileIcon(const QColor &body = Sky, bool plus = false)
{
    QIcon icon;
    icon.addPixmap(filePixmap(body, 32, plus));
    icon.addPixmap(filePixmap(body, 64, plus));
    return icon;
}

enum class Glyph { Home, Up, Undo, Redo, Pencil, Copy, Trash, Search, Restore, Help, Sparkle, Enter, Open };

QPixmap glyphPixmap(Glyph g, const QColor &ink, int px)
{
    QPixmap pm(px, px);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(px / 24.0, px / 24.0);
    p.setPen(QPen(ink, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);

    QPainterPath path;
    switch (g)
    {
    case Glyph::Home:
        path.moveTo(3.5, 11);
        path.lineTo(12, 4);
        path.lineTo(20.5, 11);
        p.drawPath(path);
        p.drawRoundedRect(QRectF(6, 10, 12, 10), 2.5, 2.5);
        p.setBrush(ink);
        p.drawRoundedRect(QRectF(10.5, 14.5, 3, 5.5), 1.2, 1.2);
        break;
    case Glyph::Up:
        p.drawLine(QPointF(12, 19.5), QPointF(12, 5));
        path.moveTo(6.5, 10.5);
        path.lineTo(12, 5);
        path.lineTo(17.5, 10.5);
        p.drawPath(path);
        break;
    case Glyph::Undo:
    case Glyph::Redo:
        if (g == Glyph::Redo)
        {
            p.translate(24, 0);
            p.scale(-1, 1);
        }
        path.moveTo(5, 9.5);
        path.lineTo(14, 9.5);
        path.cubicTo(21, 9.5, 21, 19.5, 14, 19.5);
        path.lineTo(9, 19.5);
        p.drawPath(path);
        path = QPainterPath();
        path.moveTo(9, 5.5);
        path.lineTo(5, 9.5);
        path.lineTo(9, 13.5);
        p.drawPath(path);
        break;
    case Glyph::Pencil:
        path.moveTo(15, 4.5);
        path.lineTo(19.5, 9);
        path.lineTo(9, 19.5);
        path.lineTo(4.5, 19.5);
        path.lineTo(4.5, 15);
        path.closeSubpath();
        p.drawPath(path);
        p.drawLine(QPointF(12.5, 7), QPointF(17, 11.5));
        break;
    case Glyph::Copy:
        p.drawRoundedRect(QRectF(8.5, 8.5, 11.5, 11.5), 2.5, 2.5);
        path.moveTo(15.5, 5.5);
        path.lineTo(15.5, 5);
        path.quadTo(15.5, 4, 14.5, 4);
        path.lineTo(6, 4);
        path.quadTo(4, 4, 4, 6);
        path.lineTo(4, 14.5);
        path.quadTo(4, 15.5, 5, 15.5);
        p.drawPath(path);
        break;
    case Glyph::Trash:
        p.drawLine(QPointF(4, 7), QPointF(20, 7));
        path.moveTo(9, 7);
        path.lineTo(9, 4.5);
        path.lineTo(15, 4.5);
        path.lineTo(15, 7);
        path.moveTo(6.2, 7);
        path.lineTo(7.2, 19);
        path.quadTo(7.4, 20.5, 9, 20.5);
        path.lineTo(15, 20.5);
        path.quadTo(16.6, 20.5, 16.8, 19);
        path.lineTo(17.8, 7);
        p.drawPath(path);
        p.drawLine(QPointF(10.2, 11), QPointF(10.2, 16.5));
        p.drawLine(QPointF(13.8, 11), QPointF(13.8, 16.5));
        break;
    case Glyph::Search:
        p.drawEllipse(QPointF(10.5, 10.5), 6, 6);
        p.drawLine(QPointF(15, 15), QPointF(20, 20));
        break;
    case Glyph::Restore:
        p.drawArc(QRectF(4.5, 4.5, 15, 15), 100 * 16, 290 * 16);
        path.moveTo(4.2, 6.5);
        path.lineTo(5.2, 10.6);
        path.lineTo(9.3, 9.6);
        p.drawPath(path);
        break;
    case Glyph::Help:
    {
        p.drawEllipse(QPointF(12, 12), 8.5, 8.5);
        path.moveTo(9.4, 9.6);
        path.cubicTo(9.4, 6.2, 15, 6.2, 15, 9.6);
        path.cubicTo(15, 11.6, 12, 11.8, 12, 14);
        p.drawPath(path);
        p.setPen(Qt::NoPen);
        p.setBrush(ink);
        p.drawEllipse(QPointF(12, 17.2), 1.3, 1.3);
        break;
    }
    case Glyph::Sparkle:
        p.setPen(Qt::NoPen);
        p.setBrush(ink);
        path.moveTo(11, 3);
        path.quadTo(12, 10, 19, 11);
        path.quadTo(12, 12, 11, 19);
        path.quadTo(10, 12, 3, 11);
        path.quadTo(10, 10, 11, 3);
        p.drawPath(path);
        p.drawEllipse(QPointF(18.5, 18.5), 1.8, 1.8);
        p.drawEllipse(QPointF(18.5, 4.5), 1.3, 1.3);
        break;
    case Glyph::Enter:
        path.moveTo(19, 5.5);
        path.lineTo(19, 13);
        path.lineTo(5.5, 13);
        p.drawPath(path);
        path = QPainterPath();
        path.moveTo(9.5, 9);
        path.lineTo(5.5, 13);
        path.lineTo(9.5, 17);
        p.drawPath(path);
        break;
    case Glyph::Open:
        path.moveTo(9, 5);
        path.lineTo(19, 5);
        path.lineTo(19, 15);
        p.drawPath(path);
        p.drawLine(QPointF(19, 5), QPointF(6, 18));
        break;
    }
    return pm;
}

QIcon glyphIcon(Glyph g, const QColor &ink = Plum)
{
    QColor faded = ink;
    faded.setAlpha(90);
    QIcon icon;
    for (int px : {24, 48})
    {
        icon.addPixmap(glyphPixmap(g, ink, px), QIcon::Normal);
        icon.addPixmap(glyphPixmap(g, faded, px), QIcon::Disabled);
    }
    return icon;
}

// Table item that sorts by a hidden key (folders first, sizes numerically).
class SortableItem : public QTableWidgetItem
{
public:
    using QTableWidgetItem::QTableWidgetItem;

    bool operator<(const QTableWidgetItem &other) const override
    {
        const QVariant mine = data(SortKeyRole);
        const QVariant theirs = other.data(SortKeyRole);
        if (!mine.isValid() || !theirs.isValid())
            return QTableWidgetItem::operator<(other);
        if (mine.typeId() == QMetaType::QString)
            return QString::localeAwareCompare(mine.toString(), theirs.toString()) < 0;
        return mine.toLongLong() < theirs.toLongLong();
    }
};

QFrame *makeCard(const QString &objectName = "card")
{
    QFrame *card = new QFrame;
    card->setObjectName(objectName);
    return card;
}

QLabel *makeCardTitle(const QString &text)
{
    QLabel *title = new QLabel(text);
    title->setObjectName("cardTitle");
    return title;
}

int countChildren(Folder *folder)
{
    int count = 0;
    for (Node *child = folder->children.getHead(); child != nullptr; child = child->getNext())
        count++;
    return count;
}

const QStringList &commandNames()
{
    static const QStringList names = {
        "mkdir", "touch", "ls", "cd", "find", "pwd", "tree", "cat", "write", "append", "rm",
        "restore", "bin", "rename", "mv", "cp", "save", "load", "import", "export", "undo",
        "redo", "history", "help", "exit", "quit"};
    return names;
}

const char *StyleSheet = R"(
QMainWindow, QDialog, QMessageBox, QInputDialog { background: #fff6f9; }
QWidget { color: #5a3d5c; }

QMenuBar { background: #fff6f9; padding: 4px 8px; }
QMenuBar::item { padding: 5px 12px; border-radius: 10px; background: transparent; }
QMenuBar::item:selected { background: #ffe3ee; color: #d9578a; }
QMenu { background: #ffffff; border: 1px solid #f5d5e2; border-radius: 8px; padding: 6px; }
QMenu::item { padding: 7px 26px 7px 12px; border-radius: 8px; }
QMenu::item:selected { background: #ffe3ee; color: #d9578a; }
QMenu::item:disabled { color: #cdb8c8; }
QMenu::separator { height: 1px; background: #f8e3ec; margin: 5px 8px; }
QMenu::icon { padding-left: 8px; }

QLabel#appTitle { font-size: 21px; font-weight: 800; color: #d9578a; }
QLabel#appSubtitle { color: #a88ba3; font-size: 12px; }

QFrame#card { background: #ffffff; border: 1px solid #f5d5e2; border-radius: 18px; }
QFrame#toolCard { background: #ffffff; border: 1px solid #f5d5e2; border-radius: 18px; }
QFrame#commandCard { background: #ffffff; border: 2px solid #f5d5e2; border-radius: 22px; }
QFrame#commandCard[focused="true"] { border: 2px solid #f27ba6; }
QLabel#cardTitle { color: #b07aa1; font-weight: 700; font-size: 12px; letter-spacing: 1px; }

QToolBar { background: transparent; border: none; spacing: 2px; padding: 2px; }
QToolBar::separator { width: 1px; background: #f5d5e2; margin: 6px 5px; }
QToolButton { background: transparent; border: 1px solid transparent; border-radius: 13px;
              padding: 5px 8px; color: #5a3d5c; font-weight: 600; }
QToolButton:hover { background: #ffe3ee; border-color: #ffd0e2; color: #d9578a; }
QToolButton:pressed { background: #ffd0e2; }
QToolButton:disabled { color: #cdb8c8; }
QToolButton#dangerButton:hover { background: #ffe1e6; border-color: #ffc6d0; color: #e25c7b; }
QToolButton#tinyButton { padding: 3px 8px; font-size: 11px; font-weight: 600; color: #a88ba3; }
QToolButton#tinyButton:hover { color: #d9578a; }

QPushButton { background: #ffe3ee; color: #d9578a; border: none; border-radius: 13px;
              padding: 7px 18px; font-weight: 700; min-width: 64px; }
QPushButton:hover { background: #ffd0e2; }
QPushButton:pressed { background: #ffbfd6; }
QPushButton:default, QPushButton#primaryButton { background: #f27ba6; color: #ffffff; }
QPushButton:default:hover, QPushButton#primaryButton:hover { background: #e9679a; }
QPushButton#crumb { background: transparent; color: #a88ba3; padding: 4px 8px; min-width: 0;
                    font-weight: 600; border-radius: 10px; }
QPushButton#crumb:hover { background: #ffe3ee; color: #d9578a; }
QPushButton#crumbCurrent { background: #ffe3ee; color: #d9578a; padding: 4px 12px; min-width: 0;
                           font-weight: 800; border-radius: 10px; }
QLabel#crumbSep { color: #e7b9cc; font-weight: 800; }

QTreeWidget { show-decoration-selected: 0; }
QTreeWidget::branch:selected, QTreeWidget::branch:hover { background: transparent; }
QTreeWidget, QTableWidget { background: transparent; border: none; outline: none;
                            selection-background-color: #ffe3ee; selection-color: #5a3d5c; }
QTreeWidget::item { padding: 4px 2px; border-radius: 9px; }
QTreeWidget::item:hover { background: #fff0f6; }
QTreeWidget::item:selected { background: #ffe3ee; color: #d9578a; }
QTableWidget { alternate-background-color: #fffafc; gridline-color: transparent; }
QTableWidget::item { padding: 2px 8px; border: none; }
QTableWidget::item:hover { background: #fff0f6; }
QTableWidget::item:selected { background: #ffe3ee; color: #5a3d5c; }
QHeaderView { background: transparent; }
QHeaderView::section { background: #fff0f6; color: #d9578a; font-weight: 700; border: none;
                       padding: 7px 10px; }
QHeaderView::section:first { border-top-left-radius: 10px; border-bottom-left-radius: 10px; }
QHeaderView::section:last { border-top-right-radius: 10px; border-bottom-right-radius: 10px; }

QPlainTextEdit#console { background: #fbf7ff; border: none; border-radius: 12px; padding: 8px;
                         selection-background-color: #e7dcff; }
QPlainTextEdit#fileEditor { background: #ffffff; border: 2px solid #f5d5e2; border-radius: 14px;
                            padding: 8px; selection-background-color: #ffd0e2; }
QPlainTextEdit#fileEditor:focus { border-color: #f27ba6; }

QLineEdit { background: #ffffff; border: 2px solid #f5d5e2; border-radius: 12px; padding: 6px 10px;
            selection-background-color: #ffd0e2; }
QLineEdit:focus { border-color: #f27ba6; }
QLineEdit#commandEdit { border: none; background: transparent; padding: 6px 4px; }
QLabel#promptChip { background: #ffe3ee; color: #d9578a; border-radius: 14px; padding: 6px 12px;
                    font-weight: 700; }

QLabel#emptyTitle { font-size: 16px; font-weight: 800; color: #d9578a; }
QLabel#emptyHint { color: #a88ba3; }

QSplitter::handle { background: transparent; }
QSplitter::handle:horizontal { width: 10px; }
QSplitter::handle:vertical { height: 10px; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 4px 2px; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px 4px; }
QScrollBar::handle { background: #f8cadb; border-radius: 3px; min-height: 24px; min-width: 24px; }
QScrollBar::handle:hover { background: #f27ba6; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QStatusBar { background: #fff6f9; color: #a88ba3; }
QStatusBar::item { border: none; }
QLabel#statsLabel { color: #b07aa1; font-weight: 600; padding: 0 8px; }

QToolTip { background: #5a3d5c; color: #ffffff; border: none; border-radius: 8px; padding: 5px 8px; }
)";
} // namespace

// =============================================================================

MainWindow::MainWindow(const QString &rootName, QWidget *parent)
    : QMainWindow(parent), shell(rootName.toStdString())
{
    setWindowTitle("File System Simulator");
    setWindowIcon(folderIcon(Pink));
    resize(1180, 760);

    applyTheme();
    createActions();
    createMenus();
    createLayout();
    refreshViews();

    appendStyledLine(QString("Welcome, %1! Use the buttons above, or type a command below. "
                             "Try 'help' to see them all.").arg(rootName));
    commandEdit->setFocus();
}

void MainWindow::applyTheme()
{
    qApp->setStyle(QStyleFactory::create("Fusion"));

    QFont font = qApp->font();
    font.setFamilies({"Nunito", "Quicksand", "Varela Round", "Segoe UI", "SF Pro Rounded",
                      "Ubuntu", "Noto Sans", "Helvetica Neue", "Arial"});
    font.setPointSizeF(10.5);
    qApp->setFont(font);

    QPalette palette = qApp->palette();
    palette.setColor(QPalette::Window, QColor("#fff6f9"));
    palette.setColor(QPalette::Base, Qt::white);
    palette.setColor(QPalette::AlternateBase, QColor("#fffafc"));
    palette.setColor(QPalette::Text, Plum);
    palette.setColor(QPalette::WindowText, Plum);
    palette.setColor(QPalette::ButtonText, Plum);
    palette.setColor(QPalette::Button, QColor("#ffe3ee"));
    palette.setColor(QPalette::Highlight, QColor("#ffd0e2"));
    palette.setColor(QPalette::HighlightedText, Plum);
    palette.setColor(QPalette::PlaceholderText, QColor("#c9aec3"));
    qApp->setPalette(palette);

    qApp->setStyleSheet(StyleSheet);
}

void MainWindow::createActions()
{
    auto make = [this](const QIcon &icon, const QString &text, const QString &tip,
                       const QKeySequence &shortcut = QKeySequence()) {
        QAction *action = new QAction(icon, text, this);
        action->setToolTip(shortcut.isEmpty() ? tip : tip + "  (" + shortcut.toString(QKeySequence::NativeText) + ")");
        action->setStatusTip(tip);
        if (!shortcut.isEmpty())
            action->setShortcut(shortcut);
        return action;
    };

    homeAction = make(glyphIcon(Glyph::Home), "Home", "Go back to the root folder", QKeySequence("Alt+Home"));
    upAction = make(glyphIcon(Glyph::Up), "Up", "Go to the parent folder", QKeySequence("Alt+Up"));
    newFolderAction = make(folderIcon(Butter, true), "Folder", "Create a new folder here", QKeySequence("Ctrl+Shift+N"));
    newFileAction = make(fileIcon(Sky, true), "File", "Create a new file here", QKeySequence("Ctrl+N"));
    openAction = make(glyphIcon(Glyph::Open), "Open", "Open the selected folder or file");
    renameAction = make(glyphIcon(Glyph::Pencil), "Rename", "Rename the selected item", QKeySequence("F2"));
    copyAction = make(glyphIcon(Glyph::Copy), "Copy", "Duplicate the selected item", QKeySequence("Ctrl+D"));
    deleteAction = make(glyphIcon(Glyph::Trash, Coral), "Delete", "Move the selected item to the recycle bin", QKeySequence::Delete);
    undoAction = make(glyphIcon(Glyph::Undo), "Undo", "Undo the last change", QKeySequence::Undo);
    redoAction = make(glyphIcon(Glyph::Redo), "Redo", "Redo the last undone change", QKeySequence("Ctrl+Y"));
    findAction = make(glyphIcon(Glyph::Search), "Find", "Search for a file or folder by name", QKeySequence::Find);
    binAction = make(glyphIcon(Glyph::Trash, Lavender), "Bin", "Show what's in the recycle bin");
    restoreAction = make(glyphIcon(Glyph::Restore, MintDeep), "Restore", "Bring back the most recently deleted item");
    helpAction = make(glyphIcon(Glyph::Help), "Help", "List every command", QKeySequence::HelpContents);
    clearAction = make(glyphIcon(Glyph::Sparkle, Lavender), "Clear", "Clear the console", QKeySequence("Ctrl+L"));

    connect(homeAction, &QAction::triggered, this, [this] { runShellCommand("cd"); });
    connect(upAction, &QAction::triggered, this, [this] { runShellCommand("cd .."); });
    connect(newFolderAction, &QAction::triggered, this, &MainWindow::newFolder);
    connect(newFileAction, &QAction::triggered, this, &MainWindow::newFile);
    connect(openAction, &QAction::triggered, this, &MainWindow::openSelected);
    connect(renameAction, &QAction::triggered, this, &MainWindow::renameSelected);
    connect(copyAction, &QAction::triggered, this, &MainWindow::copySelected);
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deleteSelected);
    connect(undoAction, &QAction::triggered, this, [this] { runShellCommand("undo"); });
    connect(redoAction, &QAction::triggered, this, [this] { runShellCommand("redo"); });
    connect(findAction, &QAction::triggered, this, &MainWindow::findItem);
    connect(binAction, &QAction::triggered, this, [this] { runShellCommand("bin"); });
    connect(restoreAction, &QAction::triggered, this, [this] { runShellCommand("restore"); });
    connect(helpAction, &QAction::triggered, this, [this] { runShellCommand("help"); });
    connect(clearAction, &QAction::triggered, this, [this] { outputView->clear(); });
}

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *openTreeAction = fileMenu->addAction(folderIcon(Pink), "&Open Tree...");
    openTreeAction->setShortcut(QKeySequence::Open);
    connect(openTreeAction, &QAction::triggered, this, &MainWindow::openTreeDialog);

    QAction *saveTreeAction = fileMenu->addAction("&Save Tree...");
    saveTreeAction->setShortcut(QKeySequence::Save);
    connect(saveTreeAction, &QAction::triggered, this, &MainWindow::saveTreeDialog);

    fileMenu->addSeparator();
    QAction *quitAction = fileMenu->addAction("&Quit");
    quitAction->setShortcut(QKeySequence::Quit);
    connect(quitAction, &QAction::triggered, this, &QWidget::close);

    QMenu *editMenu = menuBar()->addMenu("&Edit");
    editMenu->addAction(newFolderAction);
    editMenu->addAction(newFileAction);
    editMenu->addSeparator();
    editMenu->addAction(openAction);
    editMenu->addAction(renameAction);
    editMenu->addAction(copyAction);
    editMenu->addAction(deleteAction);
    editMenu->addSeparator();
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);

    QMenu *goMenu = menuBar()->addMenu("&Go");
    goMenu->addAction(homeAction);
    goMenu->addAction(upAction);
    goMenu->addAction(findAction);

    QMenu *binMenu = menuBar()->addMenu("&Bin");
    binMenu->addAction(binAction);
    binMenu->addAction(restoreAction);

    QMenu *helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction(helpAction);
    helpMenu->addAction(clearAction);
}

void MainWindow::createLayout()
{
    QFont monospace;
    monospace.setFamilies({"Cascadia Mono", "JetBrains Mono", "Consolas", "SF Mono", "Menlo",
                           "DejaVu Sans Mono", "Courier New"});
    monospace.setStyleHint(QFont::Monospace);
    monospace.setPointSizeF(10);

    // ---- header -------------------------------------------------------------
    QLabel *logo = new QLabel;
    logo->setPixmap(folderPixmap(Pink, 96));
    logo->setFixedSize(48, 48);
    logo->setScaledContents(true);

    QLabel *title = new QLabel("File System Simulator");
    title->setObjectName("appTitle");
    QLabel *subtitle = new QLabel(QString::fromUtf8("a tiny cozy world of folders & files ♡"));
    subtitle->setObjectName("appSubtitle");

    QVBoxLayout *titleBox = new QVBoxLayout;
    titleBox->setSpacing(0);
    titleBox->addWidget(title);
    titleBox->addWidget(subtitle);

    QHBoxLayout *headerRow = new QHBoxLayout;
    headerRow->setSpacing(12);
    headerRow->addWidget(logo);
    headerRow->addLayout(titleBox);
    headerRow->addStretch(1);

    QToolButton *helpButton = new QToolButton;
    helpButton->setDefaultAction(helpAction);
    helpButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    helpButton->setIconSize(QSize(18, 18));
    headerRow->addWidget(helpButton);

    // ---- toolbar --------------------------------------------------------------
    QToolBar *toolBar = new QToolBar;
    toolBar->setIconSize(QSize(20, 20));
    toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    toolBar->addAction(homeAction);
    toolBar->addAction(upAction);
    toolBar->addSeparator();
    toolBar->addAction(newFolderAction);
    toolBar->addAction(newFileAction);
    toolBar->addSeparator();
    toolBar->addAction(renameAction);
    toolBar->addAction(copyAction);
    toolBar->addAction(deleteAction);
    toolBar->addSeparator();
    toolBar->addAction(undoAction);
    toolBar->addAction(redoAction);
    toolBar->addSeparator();
    toolBar->addAction(findAction);
    toolBar->addAction(binAction);
    toolBar->addAction(restoreAction);
    if (QWidget *button = toolBar->widgetForAction(deleteAction))
        button->setObjectName("dangerButton");
    for (QAction *iconOnly : {undoAction, redoAction})
        if (QToolButton *button = qobject_cast<QToolButton *>(toolBar->widgetForAction(iconOnly)))
            button->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setMinimumWidth(toolBar->sizeHint().width());

    QFrame *toolCard = makeCard("toolCard");
    QHBoxLayout *toolLayout = new QHBoxLayout(toolCard);
    toolLayout->setContentsMargins(8, 4, 8, 4);
    toolLayout->addWidget(toolBar);

    // ---- folder tree (left) -------------------------------------------------
    folderView = new QTreeWidget;
    folderView->setHeaderHidden(true);
    folderView->setIconSize(QSize(20, 20));
    folderView->setIndentation(16);
    folderView->setAnimated(true);
    folderView->setToolTip("Click a folder to go there, double-click a file to open it");
    connect(folderView, &QTreeWidget::itemClicked, this, &MainWindow::onTreeItemClicked);
    connect(folderView, &QTreeWidget::itemDoubleClicked, this, &MainWindow::onTreeItemDoubleClicked);

    QFrame *treeCard = makeCard();
    QVBoxLayout *treeLayout = new QVBoxLayout(treeCard);
    treeLayout->setContentsMargins(12, 12, 8, 10);
    treeLayout->addWidget(makeCardTitle("ALL FOLDERS"));
    treeLayout->addWidget(folderView, 1);

    // ---- current folder contents (top right) --------------------------------
    breadcrumbLayout = new QHBoxLayout;
    breadcrumbLayout->setSpacing(2);
    breadcrumbLayout->setContentsMargins(0, 0, 0, 0);

    contentsView = new QTableWidget(0, 3);
    contentsView->setHorizontalHeaderLabels({"Name", "Kind", "Size"});
    contentsView->verticalHeader()->hide();
    contentsView->verticalHeader()->setDefaultSectionSize(36);
    contentsView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    contentsView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    contentsView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    contentsView->setColumnWidth(1, 170);
    contentsView->setColumnWidth(2, 110);
    contentsView->horizontalHeader()->setHighlightSections(false);
    contentsView->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    contentsView->setShowGrid(false);
    contentsView->setIconSize(QSize(24, 24));
    contentsView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    contentsView->setSelectionBehavior(QAbstractItemView::SelectRows);
    contentsView->setSelectionMode(QAbstractItemView::SingleSelection);
    contentsView->setAlternatingRowColors(true);
    contentsView->setSortingEnabled(true);
    contentsView->horizontalHeader()->setSortIndicator(0, Qt::AscendingOrder);
    contentsView->setWordWrap(false);
    contentsView->setContextMenuPolicy(Qt::CustomContextMenu);
    contentsView->installEventFilter(this);
    connect(contentsView, &QTableWidget::cellDoubleClicked, this, [this] { openSelected(); });
    connect(contentsView, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateActionStates);
    connect(contentsView, &QWidget::customContextMenuRequested, this, &MainWindow::showContentsMenu);

    // friendly empty-folder page
    QWidget *emptyPage = new QWidget;
    emptyPage->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(emptyPage, &QWidget::customContextMenuRequested, this, &MainWindow::showContentsMenu);
    QLabel *emptyPicture = new QLabel;
    emptyPicture->setPixmap(folderPixmap(QColor("#ffe7a6"), 96));
    emptyPicture->setAlignment(Qt::AlignCenter);
    QLabel *emptyTitle = new QLabel("This folder is empty");
    emptyTitle->setObjectName("emptyTitle");
    emptyTitle->setAlignment(Qt::AlignCenter);
    QLabel *emptyHint = new QLabel("Make something with the Folder or File buttons, or right-click here.");
    emptyHint->setObjectName("emptyHint");
    emptyHint->setAlignment(Qt::AlignCenter);
    emptyHint->setWordWrap(true);
    QVBoxLayout *emptyLayout = new QVBoxLayout(emptyPage);
    emptyLayout->addStretch(1);
    emptyLayout->addWidget(emptyPicture);
    emptyLayout->addWidget(emptyTitle);
    emptyLayout->addWidget(emptyHint);
    emptyLayout->addStretch(1);

    contentsStack = new QStackedWidget;
    contentsStack->addWidget(contentsView);
    contentsStack->addWidget(emptyPage);

    QFrame *contentsCard = makeCard();
    QVBoxLayout *contentsLayout = new QVBoxLayout(contentsCard);
    contentsLayout->setContentsMargins(12, 10, 12, 10);
    contentsLayout->setSpacing(8);
    contentsLayout->addLayout(breadcrumbLayout);
    contentsLayout->addWidget(contentsStack, 1);

    // ---- console (bottom right) ---------------------------------------------
    outputView = new QPlainTextEdit;
    outputView->setObjectName("console");
    outputView->setReadOnly(true);
    outputView->setFont(monospace);
    outputView->setMaximumBlockCount(5000);

    QToolButton *clearButton = new QToolButton;
    clearButton->setObjectName("tinyButton");
    clearButton->setDefaultAction(clearAction);
    clearButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    clearButton->setIconSize(QSize(14, 14));

    QHBoxLayout *consoleHeader = new QHBoxLayout;
    consoleHeader->addWidget(makeCardTitle("CONSOLE"));
    consoleHeader->addStretch(1);
    consoleHeader->addWidget(clearButton);

    QFrame *consoleCard = makeCard();
    QVBoxLayout *consoleLayout = new QVBoxLayout(consoleCard);
    consoleLayout->setContentsMargins(12, 8, 12, 12);
    consoleLayout->setSpacing(4);
    consoleLayout->addLayout(consoleHeader);
    consoleLayout->addWidget(outputView, 1);

    // ---- splitters ----------------------------------------------------------
    QSplitter *rightSplitter = new QSplitter(Qt::Vertical);
    rightSplitter->addWidget(contentsCard);
    rightSplitter->addWidget(consoleCard);
    rightSplitter->setStretchFactor(0, 3);
    rightSplitter->setStretchFactor(1, 2);
    rightSplitter->setChildrenCollapsible(false);

    QSplitter *mainSplitter = new QSplitter(Qt::Horizontal);
    mainSplitter->addWidget(treeCard);
    mainSplitter->addWidget(rightSplitter);
    mainSplitter->setStretchFactor(0, 1);
    mainSplitter->setStretchFactor(1, 3);
    mainSplitter->setSizes({270, 880});
    mainSplitter->setChildrenCollapsible(false);

    // ---- command line -------------------------------------------------------
    promptLabel = new QLabel;
    promptLabel->setObjectName("promptChip");
    promptLabel->setFont(monospace);

    commandEdit = new QLineEdit;
    commandEdit->setObjectName("commandEdit");
    commandEdit->setFont(monospace);
    commandEdit->setPlaceholderText(QString::fromUtf8("type a command and press Enter  ·  ↑ ↓ for history  ·  Tab to complete"));
    commandEdit->installEventFilter(this);
    connect(commandEdit, &QLineEdit::returnPressed, this, &MainWindow::runCommand);

    QPushButton *runButton = new QPushButton(glyphIcon(Glyph::Enter, Qt::white), "Run");
    runButton->setObjectName("primaryButton");
    runButton->setCursor(Qt::PointingHandCursor);
    connect(runButton, &QPushButton::clicked, this, &MainWindow::runCommand);

    QFrame *commandCard = makeCard("commandCard");
    QHBoxLayout *commandRow = new QHBoxLayout(commandCard);
    commandRow->setContentsMargins(8, 6, 8, 6);
    commandRow->addWidget(promptLabel);
    commandRow->addWidget(commandEdit, 1);
    commandRow->addWidget(runButton);

    // ---- assemble -----------------------------------------------------------
    QWidget *central = new QWidget;
    QVBoxLayout *centralLayout = new QVBoxLayout(central);
    centralLayout->setContentsMargins(18, 10, 18, 6);
    centralLayout->setSpacing(10);
    centralLayout->addLayout(headerRow);
    centralLayout->addWidget(toolCard);
    centralLayout->addWidget(mainSplitter, 1);
    centralLayout->addWidget(commandCard);
    setCentralWidget(central);

    statsLabel = new QLabel;
    statsLabel->setObjectName("statsLabel");
    statusBar()->addPermanentWidget(statsLabel);
    statusBar()->setSizeGripEnabled(false);
}

// ---- running commands -------------------------------------------------------

QString MainWindow::capture(const std::function<void()> &action, const std::string &input)
{
    std::ostringstream collected;
    std::istringstream answers(input);

    std::streambuf *oldOut = std::cout.rdbuf(collected.rdbuf());
    std::streambuf *oldErr = std::cerr.rdbuf(collected.rdbuf());
    std::streambuf *oldIn = std::cin.rdbuf(answers.rdbuf());

    action();

    std::cout.rdbuf(oldOut);
    std::cerr.rdbuf(oldErr);
    std::cin.rdbuf(oldIn);
    std::cin.clear();

    return QString::fromStdString(collected.str());
}

void MainWindow::appendOutput(const QString &text)
{
    QString block = text;
    if (block.endsWith('\n'))
        block.chop(1);
    if (block.isEmpty())
        return;
    for (const QString &line : block.split('\n'))
        appendStyledLine(line);
}

void MainWindow::appendStyledLine(const QString &line)
{
    static const QRegularExpression errorPattern(
        "^(mkdir|touch|cd|cat|write|append|rm|rename|mv|cp|find|save|load|import|export|"
        "restore|undo|redo|autosave|ls): ");
    static const QRegularExpression successPattern(
        "^(saved|loaded|imported|exported|restored|undone:|redone:)");

    QColor colour = Plum;
    bool bold = false;
    if (line.startsWith("Unknown command") || errorPattern.match(line).hasMatch())
        colour = Coral;
    else if (successPattern.match(line).hasMatch())
        colour = MintDeep;
    else if (line.startsWith('('))
        colour = Amber;
    else if (line.startsWith("Welcome,"))
    {
        colour = Lavender;
        bold = true;
    }
    else if (line.startsWith("Available commands:") || line.startsWith("Recycle bin (") ||
             line.startsWith("This folder contains:") || line == "bin is empty")
    {
        colour = Lavender;
        bold = true;
    }

    const QString escaped = line.isEmpty() ? QString("&nbsp;") : line.toHtmlEscaped();
    outputView->appendHtml(QString("<span style=\"color:%1;white-space:pre-wrap;%2\">%3</span>")
                               .arg(colour.name(), bold ? "font-weight:700;" : "", escaped));
}

void MainWindow::appendCommandEcho(const QString &commandLine)
{
    outputView->appendHtml(
        QString("<span style=\"color:%1;font-weight:700;\">%2</span>"
                "<span style=\"color:%3;white-space:pre-wrap;\">%4</span>")
            .arg(Rose.name(), QString::fromStdString(shell.prompt()).toHtmlEscaped(),
                 Plum.name(), commandLine.toHtmlEscaped()));
}

bool MainWindow::confirmFolderRemoval(const QString &commandLine)
{
    const QStringList words = commandLine.split(' ', Qt::SkipEmptyParts);
    if (words.size() < 2 || words[0] != "rm")
        return true;

    Node *target = shell.getTree().getCurrent()->children.find(words[1].toStdString());
    if (target == nullptr || !target->getIsFolder())
        return true;

    QMessageBox box(this);
    box.setWindowTitle("Remove folder");
    box.setIconPixmap(folderPixmap(Butter, 64));
    box.setText(QString("<b>Move folder '%1' to the recycle bin?</b>").arg(words[1].toHtmlEscaped()));
    box.setInformativeText("Everything inside it goes too. You can get it back with Restore or Undo.");
    QPushButton *yes = box.addButton("Move to bin", QMessageBox::AcceptRole);
    QPushButton *no = box.addButton("Keep it", QMessageBox::RejectRole);
    box.setDefaultButton(no);
    box.exec();
    return box.clickedButton() == yes;
}

void MainWindow::runShellCommand(const QString &line, const QString &shownAs)
{
    if (line.trimmed().isEmpty())
        return;

    appendCommandEcho(shownAs.isEmpty() ? line : shownAs);

    if (!confirmFolderRemoval(line))
    {
        appendStyledLine("rm: cancelled");
        return;
    }

    QString output = capture([&] { shell.execute(line.toStdString()); }, "y\n");
    output.remove("Are you sure you want to delete? (y/N): ");
    appendOutput(output);

    refreshViews();
    if (!shell.isRunning())
        close();
}

void MainWindow::runCommand()
{
    const QString line = commandEdit->text();
    commandEdit->clear();
    if (line.trimmed().isEmpty())
        return;

    if (commandHistory.isEmpty() || commandHistory.last() != line)
        commandHistory.append(line);
    historyIndex = commandHistory.size();
    historyDraft.clear();

    runShellCommand(line);
    commandEdit->setFocus();
}

// ---- refreshing the views ---------------------------------------------------

QString MainWindow::pathOf(Folder *folder)
{
    if (folder->getParent() == nullptr)
        return "/";

    QString path;
    for (Folder *walk = folder; walk->getParent() != nullptr; walk = walk->getParent())
        path = "/" + QString::fromStdString(walk->getName()) + path;
    return path;
}

QString MainWindow::humanSize(int bytes)
{
    if (bytes < 1024)
        return QString("%1 B").arg(bytes);
    if (bytes < 1024 * 1024)
        return QString("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    return QString("%1 MB").arg(bytes / (1024.0 * 1024.0), 0, 'f', 1);
}

void MainWindow::refreshViews()
{
    refreshFolderView();
    refreshContents();
    refreshBreadcrumbs();
    promptLabel->setText(QString::fromStdString(shell.prompt()).trimmed());
    updateActionStates();
}

void MainWindow::refreshFolderView()
{
    const int scroll = folderView->verticalScrollBar()->value();
    folderView->clear();

    Folder *root = shell.getTree().getRoot();
    QTreeWidgetItem *rootItem = new QTreeWidgetItem(folderView);
    rootItem->setText(0, QString::fromStdString(root->getName()));
    rootItem->setIcon(0, folderIcon(Pink));
    rootItem->setData(0, FolderPointerRole, QVariant::fromValue(static_cast<void *>(root)));
    rootItem->setData(0, NodePointerRole, QVariant::fromValue(static_cast<void *>(root)));
    QFont boldFont = rootItem->font(0);
    boldFont.setBold(true);
    rootItem->setFont(0, boldFont);

    addChildItems(rootItem, root);
    folderView->expandAll();
    highlightCurrentFolder();
    folderView->verticalScrollBar()->setValue(scroll);
}

void MainWindow::addChildItems(QTreeWidgetItem *parentItem, Folder *folder)
{
    static const QIcon folderTreeIcon = folderIcon(Butter);
    static const QIcon fileTreeIcon = fileIcon(Sky);

    for (Node *child = folder->children.getHead(); child != nullptr; child = child->getNext())
    {
        QTreeWidgetItem *item = new QTreeWidgetItem(parentItem);
        item->setText(0, QString::fromStdString(child->getName()));
        item->setData(0, NodePointerRole, QVariant::fromValue(static_cast<void *>(child)));

        Folder *childFolder = dynamic_cast<Folder *>(child);
        if (childFolder != nullptr)
        {
            item->setIcon(0, folderTreeIcon);
            item->setData(0, FolderPointerRole, QVariant::fromValue(static_cast<void *>(childFolder)));
            QFont boldFont = item->font(0);
            boldFont.setBold(true);
            item->setFont(0, boldFont);
            addChildItems(item, childFolder);
        }
        else
        {
            item->setIcon(0, fileTreeIcon);
            item->setForeground(0, Muted);
        }
    }
}

void MainWindow::highlightCurrentFolder()
{
    Folder *current = shell.getTree().getCurrent();
    for (QTreeWidgetItemIterator it(folderView); *it != nullptr; ++it)
    {
        if (static_cast<Folder *>((*it)->data(0, FolderPointerRole).value<void *>()) == current)
        {
            folderView->setCurrentItem(*it);
            return;
        }
    }
}

void MainWindow::refreshContents()
{
    static const QIcon folderRowIcon = folderIcon(Butter);
    static const QIcon fileRowIcon = fileIcon(Sky);

    Folder *current = shell.getTree().getCurrent();
    const QString wanted = pendingSelection.isEmpty() ? selectedName() : pendingSelection;
    pendingSelection.clear();

    const int sortColumn = contentsView->horizontalHeader()->sortIndicatorSection();
    const Qt::SortOrder sortOrder = contentsView->horizontalHeader()->sortIndicatorOrder();

    contentsView->setSortingEnabled(false);
    contentsView->setRowCount(0);

    int folders = 0;
    int files = 0;
    for (Node *child = current->children.getHead(); child != nullptr; child = child->getNext())
    {
        const int row = contentsView->rowCount();
        contentsView->insertRow(row);

        const bool isFolder = child->getIsFolder();
        const QString name = QString::fromStdString(child->getName());
        const QString group = isFolder ? "0" : "1";

        SortableItem *nameItem = new SortableItem(isFolder ? folderRowIcon : fileRowIcon, name);
        nameItem->setData(SortKeyRole, group + name.toLower());
        if (isFolder)
        {
            QFont boldFont = nameItem->font();
            boldFont.setBold(true);
            nameItem->setFont(boldFont);
        }

        QString kind;
        if (isFolder)
        {
            const int count = countChildren(static_cast<Folder *>(child));
            kind = count == 0 ? "Folder · empty" : QString("Folder · %1 item%2").arg(count).arg(count == 1 ? "" : "s");
            folders++;
        }
        else
        {
            const int dot = name.lastIndexOf('.');
            kind = (dot > 0 && dot < name.size() - 1) ? name.mid(dot + 1).toUpper() + " file" : "File";
            files++;
        }
        SortableItem *kindItem = new SortableItem(kind);
        kindItem->setData(SortKeyRole, group + kind.toLower());
        kindItem->setForeground(Muted);

        SortableItem *sizeItem = new SortableItem(humanSize(child->getSize()));
        sizeItem->setData(SortKeyRole, static_cast<qlonglong>(child->getSize()));
        sizeItem->setForeground(Muted);
        sizeItem->setToolTip(QString("%1 bytes").arg(child->getSize()));

        contentsView->setItem(row, 0, nameItem);
        contentsView->setItem(row, 1, kindItem);
        contentsView->setItem(row, 2, sizeItem);
    }

    contentsView->setSortingEnabled(true);
    contentsView->sortByColumn(sortColumn, sortOrder);
    contentsStack->setCurrentIndex(contentsView->rowCount() == 0 ? 1 : 0);

    contentsView->clearSelection();
    if (!wanted.isEmpty())
    {
        for (int row = 0; row < contentsView->rowCount(); ++row)
        {
            if (contentsView->item(row, 0)->text() == wanted)
            {
                contentsView->selectRow(row);
                contentsView->scrollToItem(contentsView->item(row, 0));
                break;
            }
        }
    }

    statsLabel->setText(QString("%1 folder%2 · %3 file%4 · %5 in %6")
                            .arg(folders).arg(folders == 1 ? "" : "s")
                            .arg(files).arg(files == 1 ? "" : "s")
                            .arg(humanSize(current->getSize()), pathOf(current)));
}

void MainWindow::refreshBreadcrumbs()
{
    while (QLayoutItem *item = breadcrumbLayout->takeAt(0))
    {
        if (item->widget())
            item->widget()->deleteLater();
        delete item;
    }

    QList<Folder *> chain;
    for (Folder *walk = shell.getTree().getCurrent(); walk != nullptr; walk = walk->getParent())
        chain.prepend(walk);

    for (int i = 0; i < chain.size(); ++i)
    {
        Folder *folder = chain[i];
        const bool isLast = (i == chain.size() - 1);

        if (i > 0)
        {
            QLabel *separator = new QLabel(QString::fromUtf8("›"));
            separator->setObjectName("crumbSep");
            breadcrumbLayout->addWidget(separator);
        }

        QPushButton *crumb = new QPushButton(QString::fromStdString(folder->getName()));
        crumb->setObjectName(isLast ? "crumbCurrent" : "crumb");
        crumb->setCursor(isLast ? Qt::ArrowCursor : Qt::PointingHandCursor);
        crumb->setFocusPolicy(Qt::NoFocus);
        if (i == 0)
        {
            crumb->setIcon(folderIcon(Pink));
            crumb->setIconSize(QSize(18, 18));
        }
        if (!isLast)
        {
            const QString target = pathOf(folder);
            connect(crumb, &QPushButton::clicked, this, [this, target] { runShellCommand("cd " + target); });
        }
        breadcrumbLayout->addWidget(crumb);
    }
    breadcrumbLayout->addStretch(1);
}

void MainWindow::updateActionStates()
{
    const bool hasSelection = !selectedName().isEmpty();
    openAction->setEnabled(hasSelection);
    renameAction->setEnabled(hasSelection);
    copyAction->setEnabled(hasSelection);
    deleteAction->setEnabled(hasSelection);

    const bool atRoot = shell.getTree().getCurrent() == shell.getTree().getRoot();
    upAction->setEnabled(!atRoot);
    homeAction->setEnabled(!atRoot);
}

// ---- selection helpers & item actions --------------------------------------

QString MainWindow::selectedName() const
{
    const QList<QTableWidgetItem *> items = contentsView->selectedItems();
    if (items.isEmpty())
        return QString();
    QTableWidgetItem *nameItem = contentsView->item(items.first()->row(), 0);
    return nameItem ? nameItem->text() : QString();
}

bool MainWindow::selectedIsFolder()
{
    const QString name = selectedName();
    if (name.isEmpty())
        return false;
    Node *node = shell.getTree().getCurrent()->children.find(name.toStdString());
    return node != nullptr && node->getIsFolder();
}

bool MainWindow::askForName(const QString &title, const QString &label, const QString &suggestion, QString &result)
{
    QString text = suggestion;
    QString prompt = label;
    while (true)
    {
        bool ok = false;
        text = QInputDialog::getText(this, title, prompt, QLineEdit::Normal, text, &ok).trimmed();
        if (!ok)
            return false;
        if (text.isEmpty())
            prompt = label + "\n\nThe name can't be empty.";
        else if (text.contains(' ') || text.contains('/'))
            prompt = label + "\n\nNames can't contain spaces or '/'. Try_underscores_instead.";
        else
        {
            result = text;
            return true;
        }
    }
}

static QString uniqueName(Folder *folder, const QString &base, const QString &extension = QString())
{
    QString candidate = base + extension;
    for (int n = 2; folder->children.find(candidate.toStdString()) != nullptr; ++n)
        candidate = QString("%1_%2%3").arg(base).arg(n).arg(extension);
    return candidate;
}

void MainWindow::newFolder()
{
    QString name;
    if (!askForName("New folder", "What should the new folder be called?",
                    uniqueName(shell.getTree().getCurrent(), "new_folder"), name))
        return;
    pendingSelection = name;
    runShellCommand("mkdir " + name);
}

void MainWindow::newFile()
{
    QString name;
    if (!askForName("New file", "What should the new file be called?",
                    uniqueName(shell.getTree().getCurrent(), "untitled", ".txt"), name))
        return;
    pendingSelection = name;
    runShellCommand("touch " + name);
}

void MainWindow::renameSelected()
{
    const QString oldName = selectedName();
    if (oldName.isEmpty())
        return;
    QString newName;
    if (!askForName("Rename", QString("New name for '%1':").arg(oldName), oldName, newName) || newName == oldName)
        return;
    pendingSelection = newName;
    runShellCommand(QString("rename %1 %2").arg(oldName, newName));
}

void MainWindow::copySelected()
{
    const QString name = selectedName();
    if (name.isEmpty())
        return;

    const int dot = selectedIsFolder() ? -1 : name.lastIndexOf('.');
    const QString base = dot > 0 ? name.left(dot) : name;
    const QString extension = dot > 0 ? name.mid(dot) : QString();

    QString copyName;
    if (!askForName("Copy", QString("Name for the copy of '%1':").arg(name),
                    uniqueName(shell.getTree().getCurrent(), base + "_copy", extension), copyName))
        return;
    pendingSelection = copyName;
    runShellCommand(QString("cp %1 %2").arg(name, copyName));
}

void MainWindow::deleteSelected()
{
    const QString name = selectedName();
    if (!name.isEmpty())
        runShellCommand("rm " + name);
}

void MainWindow::findItem()
{
    QString name;
    if (askForName("Find", "Exact name of the file or folder to look for (searches below this folder):", QString(), name))
        runShellCommand("find " + name);
}

void MainWindow::openSelected()
{
    const QString name = selectedName();
    if (name.isEmpty())
        return;
    if (selectedIsFolder())
        runShellCommand("cd " + name);
    else
        openFileViewer(name);
}

void MainWindow::openFileViewer(const QString &name)
{
    File *file = dynamic_cast<File *>(shell.getTree().getCurrent()->children.find(name.toStdString()));
    if (file == nullptr)
        return;

    const QString original = QString::fromStdString(file->getContent());

    QDialog dialog(this);
    dialog.setWindowTitle(name);
    dialog.resize(560, 420);

    QLabel *picture = new QLabel;
    picture->setPixmap(filePixmap(Sky, 80));
    picture->setFixedSize(40, 40);
    picture->setScaledContents(true);
    QLabel *title = new QLabel(name);
    title->setObjectName("appTitle");
    QLabel *details = new QLabel(QString("%1 · in %2").arg(humanSize(file->getSize()), pathOf(shell.getTree().getCurrent())));
    details->setObjectName("appSubtitle");
    QVBoxLayout *titleBox = new QVBoxLayout;
    titleBox->setSpacing(0);
    titleBox->addWidget(title);
    titleBox->addWidget(details);
    QHBoxLayout *header = new QHBoxLayout;
    header->setSpacing(12);
    header->addWidget(picture);
    header->addLayout(titleBox, 1);

    QPlainTextEdit *editor = new QPlainTextEdit(original);
    editor->setObjectName("fileEditor");
    editor->setPlaceholderText("This file is empty. Type something lovely...");
    editor->setFont(outputView->font());

    QDialogButtonBox *buttons = new QDialogButtonBox;
    QPushButton *saveButton = buttons->addButton("Save", QDialogButtonBox::AcceptRole);
    saveButton->setObjectName("primaryButton");
    buttons->addButton("Close", QDialogButtonBox::RejectRole);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(20, 18, 20, 16);
    layout->setSpacing(12);
    layout->addLayout(header);
    layout->addWidget(editor, 1);
    layout->addWidget(buttons);

    if (dialog.exec() != QDialog::Accepted)
        return;

    const QString text = editor->toPlainText();
    if (text == original)
        return;

    // Show a short version of the write command in the console.
    QString preview = text.section('\n', 0, 0);
    if (preview.size() > 40 || text.contains('\n'))
        preview = preview.left(40) + QString::fromUtf8("…");
    pendingSelection = name;
    runShellCommand(QString("write %1 %2").arg(name, text), QString("write %1 %2").arg(name, preview));
}

void MainWindow::showContentsMenu(const QPoint &pos)
{
    QWidget *source = qobject_cast<QWidget *>(sender());
    QMenu menu(this);

    if (source == contentsView)
    {
        QTableWidgetItem *item = contentsView->itemAt(pos);
        if (item != nullptr)
            contentsView->selectRow(item->row());
        else
            contentsView->clearSelection();
    }

    if (source == contentsView && !selectedName().isEmpty())
    {
        menu.addAction(openAction);
        menu.addAction(renameAction);
        menu.addAction(copyAction);
        menu.addSeparator();
        menu.addAction(deleteAction);
        menu.addSeparator();
    }
    menu.addAction(newFolderAction);
    menu.addAction(newFileAction);
    if (upAction->isEnabled())
    {
        menu.addSeparator();
        menu.addAction(upAction);
    }

    menu.exec(source ? source->mapToGlobal(pos) : QCursor::pos());
}

// ---- tree clicks ------------------------------------------------------------

void MainWindow::onTreeItemClicked(QTreeWidgetItem *item)
{
    Folder *folder = static_cast<Folder *>(item->data(0, FolderPointerRole).value<void *>());
    if (folder == nullptr || folder == shell.getTree().getCurrent())
        return;
    runShellCommand("cd " + pathOf(folder));
}

void MainWindow::onTreeItemDoubleClicked(QTreeWidgetItem *item)
{
    Node *node = static_cast<Node *>(item->data(0, NodePointerRole).value<void *>());
    if (node == nullptr || node->getIsFolder())
        return;

    const QString name = QString::fromStdString(node->getName());
    Folder *parent = node->getParent();
    if (parent != nullptr && parent != shell.getTree().getCurrent())
        runShellCommand("cd " + pathOf(parent));
    pendingSelection = name;
    refreshContents();
    openFileViewer(name);
}

// ---- keyboard conveniences --------------------------------------------------

void MainWindow::recallHistory(int step)
{
    if (commandHistory.isEmpty())
        return;
    if (historyIndex == commandHistory.size())
        historyDraft = commandEdit->text();

    historyIndex = qBound(0, historyIndex + step, static_cast<int>(commandHistory.size()));
    commandEdit->setText(historyIndex == commandHistory.size() ? historyDraft : commandHistory[historyIndex]);
}

void MainWindow::completeCommand()
{
    const QString text = commandEdit->text();
    const int lastSpace = text.lastIndexOf(' ');
    const QString prefix = text.mid(lastSpace + 1);
    const bool completingCommand = text.left(lastSpace + 1).trimmed().isEmpty();

    QStringList candidates;
    if (completingCommand)
        candidates = commandNames();
    else
        for (Node *child = shell.getTree().getCurrent()->children.getHead(); child != nullptr; child = child->getNext())
            candidates << QString::fromStdString(child->getName());

    QStringList matches;
    for (const QString &candidate : candidates)
        if (candidate.startsWith(prefix))
            matches << candidate;
    if (matches.isEmpty())
        return;

    QString common = matches.first();
    for (const QString &match : matches)
        while (!match.startsWith(common))
            common.chop(1);

    if (matches.size() == 1)
        commandEdit->setText(text.left(lastSpace + 1) + common + (completingCommand ? " " : ""));
    else if (common.size() > prefix.size())
        commandEdit->setText(text.left(lastSpace + 1) + common);
    else
        outputView->appendHtml(QString("<span style=\"color:%1;\">%2</span>")
                                   .arg(Lavender.name(), matches.join("   ").toHtmlEscaped()));
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::FocusIn && watched == commandEdit)
    {
        commandEdit->parentWidget()->setProperty("focused", true);
        commandEdit->parentWidget()->style()->polish(commandEdit->parentWidget());
    }
    else if (event->type() == QEvent::FocusOut && watched == commandEdit)
    {
        commandEdit->parentWidget()->setProperty("focused", false);
        commandEdit->parentWidget()->style()->polish(commandEdit->parentWidget());
    }
    else if (event->type() == QEvent::KeyPress)
    {
        QKeyEvent *key = static_cast<QKeyEvent *>(event);
        if (watched == commandEdit)
        {
            switch (key->key())
            {
            case Qt::Key_Up:
                recallHistory(-1);
                return true;
            case Qt::Key_Down:
                recallHistory(+1);
                return true;
            case Qt::Key_Tab:
                completeCommand();
                return true;
            default:
                break;
            }
        }
        else if (watched == contentsView)
        {
            if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter)
            {
                openSelected();
                return true;
            }
            if (key->key() == Qt::Key_Backspace && upAction->isEnabled())
            {
                runShellCommand("cd ..");
                return true;
            }
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

// ---- open / save / autosave -------------------------------------------------

bool MainWindow::openTree(const QString &path)
{
    bool ok = false;
    appendOutput(capture([&] { ok = shell.loadTree(path.toStdString()); }, ""));
    refreshViews();
    return ok;
}

void MainWindow::openTreeDialog()
{
    const QString path = QFileDialog::getOpenFileName(this, "Open Tree");
    if (!path.isEmpty())
        openTree(path);
}

void MainWindow::saveTreeDialog()
{
    const QString path = QFileDialog::getSaveFileName(this, "Save Tree");
    if (path.isEmpty())
        return;

    appendOutput(capture([&] { shell.saveTree(path.toStdString()); }, ""));
}

void MainWindow::setAutosavePath(const QString &path)
{
    appendOutput(capture([&] { shell.enableAutosave(path.toStdString()); }, ""));
    refreshViews();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    shell.autosave();
    event->accept();
}
