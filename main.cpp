#include <QApplication>
#include <QFontDatabase>
#include "views/LoginWindow.h"
#include "views/MainWindow.h"
#include "models/DataStore.h"
#include "styles/Styles.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Cafeteria MS");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("University");

    // Apply global stylesheet
    app.setStyleSheet(Styles::appStyle());

    // Show login
    LoginWindow login;
    if (login.exec() != QDialog::Accepted) return 0;

    // Show main window
    MainWindow window;
    window.show();

    return app.exec();
}
