#include <QApplication>
#include <QFormLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QWidget>
#include <random>

int main(int argc, char *argv[]) {
	QApplication app(argc, argv);

	QWidget window;
	window.setWindowTitle("Генератор случайных чисел");
	auto *minInt = new QSpinBox;
	minInt->setRange(-10000, 10000);

	auto *maxInt = new QSpinBox;
	maxInt->setRange(-10000, 10000);

	auto *button = new QPushButton("Сгенерировать число");
	std::mt19937 generator(std::random_device{}());
	QObject::connect(button, &QPushButton::clicked, &window, [&]() {
		int min = minInt->value();
		int max = maxInt->value();
		if (min > max) {
			QMessageBox::warning(&window, "Ошибка",
			                     "Min не может быть больше Max");
			return;
		}
		std::uniform_int_distribution<int> distribution(min, max);
		QMessageBox::information(&window, "Случайное число",
		                         QString::number(distribution(generator)));
	});
	auto *layot = new QFormLayout(&window);
	layot->addRow("Min: ", minInt);
	layot->addRow("Max: ", maxInt);
	layot->addRow(button);
	window.show();

	return app.exec();
}
