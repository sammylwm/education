#include <QApplication>
#include <QDateTime>
#include <QFrame>
#include <QLabel>
#include <QLocale>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[]) {
	QApplication app(argc, argv);

	QWidget window;
	window.setStyleSheet(R"(
		QWidget {
			background: #101522;
			color: #edf2ff;
			font-family: "Segoe UI", "DejaVu Sans", sans-serif;
		}
		QFrame#card {
			background: #1a2235;
			border: 1px solid #2b3852;
			border-radius: 24px;
		}
		QLabel {
			background: transparent;
			border: none;
		}
		QLabel#heading {
			color: #93a4c5;
			font-size: 12px;
			font-weight: 600;
		}
		QLabel#time {
			color: #8dd9ff;
			font-family: "DejaVu Sans Mono", monospace;
			font-size: 52px;
			font-weight: 700;
		}
		QLabel#date {
			color: #c0cce2;
			font-size: 16px;
		}
	)");

	auto *layout = new QVBoxLayout(&window);
	layout->setContentsMargins(24, 24, 24, 24);

	auto *card = new QFrame(&window);
	card->setObjectName("card");
	layout->addWidget(card);

	auto *cardLayout = new QVBoxLayout(card);
	cardLayout->setContentsMargins(24, 28, 24, 28);
	cardLayout->setSpacing(12);

	auto *timeLabel = new QLabel(card);
	timeLabel->setObjectName("time");
	timeLabel->setAlignment(Qt::AlignCenter);

	cardLayout->addStretch();
	cardLayout->addWidget(timeLabel);
	cardLayout->addStretch();

	auto updateClock = [timeLabel]() {
		const auto now = QDateTime::currentDateTime();
		timeLabel->setText(now.toString("HH:mm:ss"));
	};

	QTimer timer;
	QObject::connect(&timer, &QTimer::timeout, &window, updateClock);
	updateClock();
	timer.start(1000);

	window.show();
	return app.exec();
}
