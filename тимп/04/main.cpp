#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>
#include <QTextStream>
#include <QVBoxLayout>
#include <QWidget>
#include <qboxlayout.h>
#include <qgridlayout.h>
#include <qobject.h>
#include <qpushbutton.h>

int main(int argc, char *argv[]) {
	QApplication app(argc, argv);
	QWidget window;

	auto *mainLayout = new QVBoxLayout(&window);
	auto *gridLayout = new QGridLayout(&window);

	auto *chooseButton = new QPushButton("Choose file");
	auto *pathLabel = new QLineEdit;
	pathLabel->setPlaceholderText("Path to file");
	QObject::connect(chooseButton, &QPushButton::clicked, &window,
	                 [&window, pathLabel]() {
		                 const QString path = QFileDialog::getOpenFileName(
		                     &window, "Choose file", pathLabel->text());
		                 if (!path.isEmpty()) {
			                 pathLabel->setText(path);
		                 }
	                 });
	auto *fileLayout = new QVBoxLayout;
	fileLayout->setSpacing(4);
	fileLayout->addWidget(pathLabel);
	fileLayout->addWidget(chooseButton);

	auto *createButton = new QPushButton("Create file");
	auto *deleteButton = new QPushButton("Delete file");
	auto *renameButton = new QPushButton("Rename file");
	auto *readButton = new QPushButton("Read file");
	auto *writeButton = new QPushButton("Write file");
	auto *getInfoButton = new QPushButton("Get file info");

	auto *infoEdit = new QTextEdit;
	infoEdit->setPlaceholderText("Information");

	gridLayout->addWidget(createButton, 0, 0);
	gridLayout->addWidget(deleteButton, 0, 1);

	gridLayout->addWidget(renameButton, 1, 0);
	gridLayout->addWidget(readButton, 1, 1);

	gridLayout->addWidget(writeButton, 2, 0);
	gridLayout->addWidget(getInfoButton, 2, 1);

	mainLayout->addLayout(fileLayout);
	mainLayout->addWidget(infoEdit, 1);
	mainLayout->addLayout(gridLayout);

	QObject::connect(
	    createButton, &QPushButton::clicked, &window,
	    [&createButton, &pathLabel, &window]() {
		    const QString path = pathLabel->text();

		    if (path.isEmpty()) {
			    QMessageBox::warning(&window, "Error", "Enter a file path");
			    return;
		    }

		    if (QFile::exists(path)) {
			    QMessageBox::information(&window, "Information",
				                         "File already exists");
			    return;
		    }

		    QFile file(path);

		    if (!file.open(QIODevice::WriteOnly | QIODevice::NewOnly)) {
			    QMessageBox::warning(&window, "Error", file.errorString());
			    return;
		    }

		    file.close();
		    QMessageBox::information(&window, "Done", "File created");
	    });
	QObject::connect(
	    deleteButton, &QPushButton::clicked, &window,
	    [pathLabel, infoEdit, &window]() {
		    const QString path = pathLabel->text();
		    if (path.isEmpty() || !QFileInfo(path).isFile()) {
			    QMessageBox::warning(&window, "Error",
				                     "Select an existing file");
			    return;
		    }
		    if (QMessageBox::question(
		            &window, "Delete file",
		            "Permanently delete this file?\n" + path,
		            QMessageBox::Yes | QMessageBox::No,
		            QMessageBox::No) != QMessageBox::Yes) {
			    return;
		    }
		    QFile file(path);
		    if (!file.remove()) {
			    QMessageBox::warning(&window, "Error", file.errorString());
			    return;
		    }
		    pathLabel->clear();
		    infoEdit->clear();
		    QMessageBox::information(&window, "Done", "File deleted");
	    });
	QObject::connect(
	    renameButton, &QPushButton::clicked, &window, [pathLabel, &window]() {
		    const QString path = pathLabel->text();
		    const QFileInfo info(path);
		    if (path.isEmpty() || !info.isFile()) {
			    QMessageBox::warning(&window, "Error",
				                     "Select an existing file");
			    return;
		    }
		    bool accepted = false;
		    const QString name = QInputDialog::getText(
		        &window, "Rename file",
		        "New name including extension:", QLineEdit::Normal, info.fileName(),
		        &accepted);
		    if (!accepted) {
			    return;
		    }
		    if (name.trimmed().isEmpty() || name == "." || name == ".." ||
			    name.contains('/') || name.contains('\\')) {
			    QMessageBox::warning(&window, "Error",
				                     "Enter a valid file name without a path");
			    return;
		    }
		    if (name == info.fileName()) {
			    return;
		    }
		    const QString newPath = info.absoluteDir().filePath(name);
		    if (QFileInfo::exists(newPath)) {
			    QMessageBox::warning(&window, "Error",
				                     "A file with this name already exists");
			    return;
		    }
		    QFile file(path);
		    if (!file.rename(newPath)) {
			    QMessageBox::warning(&window, "Error", file.errorString());
			    return;
		    }
		    pathLabel->setText(newPath);
		    QMessageBox::information(&window, "Done", "File renamed");
	    });
	QObject::connect(
	    readButton, &QPushButton::clicked, &window,
	    [&readButton, &pathLabel, &window, &infoEdit]() {
		    QFile file(pathLabel->text());

		    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
			    QMessageBox::warning(&window, "Error", file.errorString());
			    return;
		    }

		    infoEdit->setPlainText(QString::fromUtf8(file.readAll()));
	    });
	QObject::connect(
	    writeButton, &QPushButton::clicked, &window,
	    [pathLabel, &window, infoEdit]() {
		    const QString path = pathLabel->text();

		    if (path.isEmpty()) {
			    QMessageBox::warning(&window, "Error", "Enter a file path");
			    return;
		    }

		    if (!QFile::exists(path)) {
			    QMessageBox::information(&window, "Information",
				                         "File does not exist");
			    return;
		    }

		    QFile file(path);

		    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
			    QMessageBox::warning(&window, "Error", file.errorString());
			    return;
		    }

		    QTextStream out(&file);
		    out << infoEdit->toPlainText();
		    out.flush();

		    if (out.status() != QTextStream::Ok || !file.flush()) {
			    QMessageBox::warning(&window, "Error", file.errorString());
			    return;
		    }
		    file.close();
		    QMessageBox::information(&window, "Done", "File updated");
	    });
	QObject::connect(
	    getInfoButton, &QPushButton::clicked, &window, [pathLabel, &window]() {
		    const QString path = pathLabel->text();
		    const QFileInfo info(path);
		    if (path.isEmpty() || !info.isFile()) {
			    QMessageBox::warning(&window, "Error",
				                     "Select an existing file");
			    return;
		    }
		    const QString details =
		        QString("Name: %1\nPath: %2\nSize: %3 bytes\n"
				        "Last modified: %4\nReadable: %5\nWritable: %6")
		            .arg(info.fileName())
		            .arg(info.absoluteFilePath())
		            .arg(info.size())
		            .arg(info.lastModified().toString("dd.MM.yyyy HH:mm:ss"))
		            .arg(info.isReadable() ? "Yes" : "No")
		            .arg(info.isWritable() ? "Yes" : "No");
		    QMessageBox::information(&window, "File information", details);
	    });

	window.show();
	return app.exec();
}
