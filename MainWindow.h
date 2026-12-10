#pragma once
#include <QMainWindow>
#include <QString>
#include <QStringList>
#include <functional>
#include <string>
#include "Shell.h"

class QTreeWidget;
class QTreeWidgetItem;
class QTableWidget;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QCloseEvent;
class QStackedWidget;
class QHBoxLayout;
class QAction;
class QIcon;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    Shell shell;

    // widgets
    QTreeWidget *folderView;
    QTableWidget *contentsView;
    QStackedWidget *contentsStack;
    QHBoxLayout *breadcrumbLayout;
    QPlainTextEdit *outputView;
    QLabel *promptLabel;
    QLineEdit *commandEdit;
    QLabel *statsLabel;

    // actions shared by the toolbar, menus and right-click menu
    QAction *homeAction;
    QAction *upAction;
    QAction *newFolderAction;
    QAction *newFileAction;
    QAction *openAction;
    QAction *renameAction;
    QAction *copyAction;
    QAction *deleteAction;
    QAction *undoAction;
    QAction *redoAction;
    QAction *findAction;
    QAction *binAction;
    QAction *restoreAction;
    QAction *helpAction;
    QAction *clearAction;

    // command-line conveniences
    QStringList commandHistory;
    int historyIndex = 0;
    QString historyDraft;
    QString pendingSelection;

    void applyTheme();
    void createActions();
    void createMenus();
    void createLayout();

    void refreshViews();
    void refreshFolderView();
    void addChildItems(QTreeWidgetItem *parentItem, Folder *folder);
    void highlightCurrentFolder();
    void refreshContents();
    void refreshBreadcrumbs();
    void updateActionStates();

    QString capture(const std::function<void()> &action, const std::string &input);
    void appendOutput(const QString &text);
    void appendCommandEcho(const QString &commandLine);
    void appendStyledLine(const QString &line);
    bool confirmFolderRemoval(const QString &commandLine);

    // Runs a command through the real shell so the console shows exactly what
    // the buttons do. 'shownAs' lets long commands (like write) echo shorter.
    void runShellCommand(const QString &line, const QString &shownAs = QString());

    QString selectedName() const;
    bool selectedIsFolder();
    bool askForName(const QString &title, const QString &label, const QString &suggestion, QString &result);
    void openFileViewer(const QString &name);
    void completeCommand();
    void recallHistory(int step);

    static QString pathOf(Folder *folder);
    static QString humanSize(int bytes);

protected:
    void closeEvent(QCloseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void runCommand();
    void onTreeItemClicked(QTreeWidgetItem *item);
    void onTreeItemDoubleClicked(QTreeWidgetItem *item);
    void openSelected();
    void showContentsMenu(const QPoint &pos);
    void newFolder();
    void newFile();
    void renameSelected();
    void copySelected();
    void deleteSelected();
    void findItem();
    void openTreeDialog();
    void saveTreeDialog();

public:
    explicit MainWindow(const QString &rootName, QWidget *parent = nullptr);

    bool openTree(const QString &path);
    void setAutosavePath(const QString &path);
};
