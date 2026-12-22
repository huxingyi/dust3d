#include "document.h"
#include "document_window.h"
#include "theme.h"
#include "version.h"
#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QSurfaceFormat>
#include <cstdio>
#include <dust3d/base/string.h>
#include <iostream>

static QApplication* g_app = nullptr;
static std::vector<DocumentWindow*> g_windowList;
static QStringList g_openFileList;
static QStringList g_waitingExportList;
static QString g_pasteXmlFile;
static int g_finishedExportFileNum = 0;
static int g_totalExportFileNum = 0;
static int g_succeedExportNum = 0;
static int g_exitCode = -1;

static auto checkToSafelyExit = []() {
    if (-1 == g_exitCode)
        return;
    for (int i = 0; i < (int)g_windowList.size(); ++i) {
        if (g_windowList[i]->isWorking())
            return;
    }
    g_app->exit(g_exitCode);
};

// Print the rig templates compiled into the application as one XML document
// (<rigs><rig type="...">...</rig>...</rigs>), for tools that assign bone names.
static int listRigs()
{
    std::string output = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<rigs>\n";
    for (const auto& filePath : Document::rigTemplateFiles()) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            std::cerr << "Failed to open rig template: " << filePath.toStdString() << std::endl;
            return 1;
        }
        QString content = QString::fromUtf8(file.readAll());
        int declarationEnd = content.startsWith("<?xml") ? content.indexOf("?>") : -1;
        if (declarationEnd >= 0)
            content = content.mid(declarationEnd + 2);
        output += content.trimmed().toStdString() + "\n";
    }
    output += "</rigs>\n";
    std::cout << output;
    return 0;
}

int main(int argc, char* argv[])
{
    for (int i = 1; i < argc; ++i) {
        if (0 == strcmp(argv[i], "-list-rigs"))
            return listRigs();
    }

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

#if !defined(Q_OS_WASM)
    QSurfaceFormat format = QSurfaceFormat::defaultFormat();
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setProfile(QSurfaceFormat::OpenGLContextProfile::CoreProfile);
    format.setVersion(3, 3);
    format.setAlphaBufferSize(8);
    QSurfaceFormat::setDefaultFormat(format);
#endif

    g_app = new QApplication(argc, argv);

    Theme::initialize();

    QCoreApplication::setApplicationName(APP_NAME);
    QCoreApplication::setOrganizationName(APP_COMPANY);
    QCoreApplication::setOrganizationDomain(APP_HOMEPAGE_URL);

    // Batch mode: when an export target is given, run without showing any window.
    bool batchMode = false;
    for (int i = 1; i < argc; ++i) {
        if (0 == strcmp(argv[i], "-output") || 0 == strcmp(argv[i], "-o"))
            batchMode = true;
    }

    DocumentWindow* firstWindow = DocumentWindow::createDocumentWindow(!batchMode);

    bool toggleColor = false;
    for (int i = 1; i < argc; ++i) {
        if ('-' == argv[i][0]) {
            if (0 == strcmp(argv[i], "-output") || 0 == strcmp(argv[i], "-o")) {
                ++i;
                if (i < argc)
                    g_waitingExportList.append(argv[i]);
                continue;
            } else if (0 == strcmp(argv[i], "-paste-xml")) {
                ++i;
                if (i < argc)
                    g_pasteXmlFile = argv[i];
                continue;
            } else if (0 == strcmp(argv[i], "-toggle-color")) {
                ++i;
                if (i < argc)
                    toggleColor = dust3d::String::isTrue(argv[i]);
                continue;
            }
            qDebug() << "Unknown option:" << argv[i];
            continue;
        }
        QString arg = argv[i];
        if (arg.endsWith(".ds3")) {
            g_openFileList.append(arg);
            continue;
        }
    }

    if (!g_openFileList.empty()) {
        g_windowList.push_back(firstWindow);
        for (int i = 1; i < g_openFileList.size(); ++i) {
            g_windowList.push_back(DocumentWindow::createDocumentWindow(!batchMode));
        }
        if (toggleColor) {
            for (auto& it : g_windowList)
                it->toggleRenderColor();
        }
        if (!g_waitingExportList.empty() && g_openFileList.size() == 1) {
            g_totalExportFileNum = g_openFileList.size() * g_waitingExportList.size();
            for (int i = 0; i < g_openFileList.size(); ++i) {
                QObject::connect(g_windowList[i], &DocumentWindow::workingStatusChanged, g_app, checkToSafelyExit);
            }
            for (int i = 0; i < g_openFileList.size(); ++i) {
                QObject::connect(g_windowList[i], &DocumentWindow::waitingExportFinished, g_app, [&](const QString& filename, bool isSuccessful) {
                    qDebug() << "Export to" << filename << (isSuccessful ? "isSuccessful" : "failed");
                    ++g_finishedExportFileNum;
                    if (isSuccessful)
                        ++g_succeedExportNum;
                    if (g_finishedExportFileNum == g_totalExportFileNum) {
                        if (g_succeedExportNum == g_totalExportFileNum) {
                            g_exitCode = 0;
                            checkToSafelyExit();
                            return;
                        }
                        g_exitCode = 1;
                        checkToSafelyExit();
                        return;
                    }
                });
            }
            for (int i = 0; i < g_openFileList.size(); ++i) {
                QObject::connect(g_windowList[i]->document(), &Document::exportReady, g_windowList[i], &DocumentWindow::checkExportWaitingList);
                g_windowList[i]->setExportWaitingList(g_waitingExportList);
            }
        }
        for (int i = 0; i < g_openFileList.size(); ++i) {
            g_windowList[i]->openPathAs(g_openFileList[i], g_openFileList[i]);
        }
        if (!g_pasteXmlFile.isEmpty()) {
            for (int i = 0; i < (int)g_windowList.size(); ++i) {
                g_windowList[i]->document()->pasteFromXmlFile(g_pasteXmlFile);
            }
        }
    } else if (!g_pasteXmlFile.isEmpty()) {
        g_windowList.push_back(firstWindow);
        if (!g_waitingExportList.empty()) {
            g_totalExportFileNum = g_waitingExportList.size();
            QObject::connect(firstWindow, &DocumentWindow::workingStatusChanged, g_app, checkToSafelyExit);
            QObject::connect(firstWindow, &DocumentWindow::waitingExportFinished, g_app, [&](const QString& filename, bool isSuccessful) {
                qDebug() << "Export to" << filename << (isSuccessful ? "isSuccessful" : "failed");
                ++g_finishedExportFileNum;
                if (isSuccessful)
                    ++g_succeedExportNum;
                if (g_finishedExportFileNum == g_totalExportFileNum) {
                    if (g_succeedExportNum == g_totalExportFileNum) {
                        g_exitCode = 0;
                        checkToSafelyExit();
                        return;
                    }
                    g_exitCode = 1;
                    checkToSafelyExit();
                    return;
                }
            });
            QObject::connect(firstWindow->document(), &Document::exportReady, firstWindow, &DocumentWindow::checkExportWaitingList);
            firstWindow->setExportWaitingList(g_waitingExportList);
        }
        firstWindow->document()->pasteFromXmlFile(g_pasteXmlFile);
    }
#if defined(Q_OS_WASM)
    return 0;
#else
    int exitCode = g_app->exec();
    while (!DocumentWindow::documentWindows().empty())
        delete DocumentWindow::documentWindows().begin()->first;
    delete g_app;
    g_app = nullptr;
    return exitCode;
#endif
}
