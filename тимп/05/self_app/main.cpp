#include <QApplication>
#include <QDate>
#include <QDir>
#include <QHBoxLayout>
#include <QImageReader>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPainter>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <array>

class ImagePreview : public QWidget {
  public:
	explicit ImagePreview(QWidget *parent = nullptr) : QWidget(parent) {
		setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	}

	void setImage(const QImage &image) {
		image_ = image;
		update();
	}

  protected:
	void paintEvent(QPaintEvent *) override {
		QPainter painter(this);
		painter.fillRect(rect(), palette().brush(QPalette::Base));

		if (image_.isNull()) {
			return;
		}

		painter.setRenderHint(QPainter::SmoothPixmapTransform);
		QRect target(QPoint(),
		             image_.size().scaled(size(), Qt::KeepAspectRatio));
		target.moveCenter(rect().center());
		painter.drawImage(target, image_);
	}

  private:
	QImage image_;
};

struct Holiday {
	int month;
	int day;
	QString greeting;
};

struct Occasion {
	QDate date;
	QString greeting;
};

Occasion nextHoliday(const QDate &today) {
	const std::array<Holiday, 10> holidays{{
	    {1, 7, QStringLiteral("С Рождеством Христовым!")},
	    {1, 19, QStringLiteral("С Крещением Господним!")},
	    {2, 15, QStringLiteral("Со Сретением Господним!")},
	    {4, 7, QStringLiteral("С Благовещением Пресвятой Богородицы!")},
	    {8, 19, QStringLiteral("С Преображением Господним!")},
	    {8, 28, QStringLiteral("С Успением Пресвятой Богородицы!")},
	    {9, 21, QStringLiteral("С Рождеством Пресвятой Богородицы!")},
	    {9, 27, QStringLiteral("С Воздвижением Креста Господня!")},
	    {10, 14, QStringLiteral("С Покровом Пресвятой Богородицы!")},
	    {12, 4, QStringLiteral("С Введением во храм Пресвятой Богородицы!")},
	}};

	for (const auto &holiday : holidays) {
		const QDate date(today.year(), holiday.month, holiday.day);
		if (date >= today) {
			return {date, holiday.greeting};
		}
	}

	const auto &first = holidays.front();
	return {QDate(today.year() + 1, first.month, first.day), first.greeting};
}

QImage makeCard(const Occasion &occasion) {
	QImage card(900, 600, QImage::Format_RGB32);
	card.fill(QColor("#faf7ef"));

	QPainter painter(&card);
	painter.setRenderHint(QPainter::Antialiasing);
	painter.setPen(QPen(QColor("#48443f"), 3));

	painter.drawLine(240, 294, 660, 294);
	painter.drawRect(300, 215, 300, 79);
	painter.drawRect(380, 161, 140, 54);
	painter.drawLine(300, 215, 380, 180);
	painter.drawLine(520, 180, 600, 215);

	painter.drawArc(QRect(372, 99, 156, 124), 0, 180 * 16);
	painter.drawLine(372, 161, 528, 161);
	painter.drawLine(450, 61, 450, 99);
	painter.drawLine(434, 75, 466, 75);

	painter.drawRect(329, 236, 26, 35);
	painter.drawRect(545, 236, 26, 35);
	painter.drawRect(439, 174, 22, 28);
	painter.drawArc(QRect(426, 224, 48, 48), 0, 180 * 16);
	painter.drawLine(426, 248, 426, 294);
	painter.drawLine(474, 248, 474, 294);

	QFont heading(QStringLiteral("Serif"));
	heading.setPixelSize(49);
	heading.setItalic(true);
	painter.setFont(heading);
	painter.setPen(QColor("#41382f"));
	painter.drawText(QRect(85, 312, 730, 133),
	                 Qt::AlignCenter | Qt::TextWordWrap, occasion.greeting);

	const QLocale russian(QLocale::Russian, QLocale::Russia);
	QFont dateFont(QStringLiteral("Serif"));
	dateFont.setPixelSize(27);
	painter.setFont(dateFont);
	painter.drawText(
	    QRect(85, 457, 730, 46), Qt::AlignCenter,
	    russian.toString(occasion.date, QStringLiteral("d MMMM yyyy")));
	painter.end();

	return card;
}

int main(int argc, char *argv[]) {
	QApplication app(argc, argv);
	QWidget window;
	window.setWindowTitle(QStringLiteral("Изображения и открытки"));
	auto *layout = new QVBoxLayout(&window);

	auto *pathLabel =
	    new QLabel(QStringLiteral("Полный путь к изображению"), &window);
	auto *imagePath = new QLineEdit(&window);
	imagePath->setObjectName(QStringLiteral("imagePath"));
	imagePath->setPlaceholderText(QStringLiteral("/home/user/photo.png"));
	imagePath->setClearButtonEnabled(true);
	pathLabel->setBuddy(imagePath);
	layout->addWidget(pathLabel);

	auto *loadButton = new QPushButton(QStringLiteral("Загрузить"), &window);
	loadButton->setObjectName(QStringLiteral("loadImage"));
	auto *pathRow = new QHBoxLayout;
	pathRow->addWidget(imagePath, 1);
	pathRow->addWidget(loadButton);
	layout->addLayout(pathRow);

	auto *cardButton =
	    new QPushButton(QStringLiteral("Показать открытку"), &window);
	cardButton->setObjectName(QStringLiteral("showCard"));
	auto *status = new QLabel(&window);
	status->setObjectName(QStringLiteral("status"));
	status->setTextFormat(Qt::PlainText);
	status->setWordWrap(true);
	auto *cardRow = new QHBoxLayout;
	cardRow->addWidget(cardButton);
	cardRow->addWidget(status, 1);
	layout->addLayout(cardRow);

	auto *preview = new ImagePreview(&window);
	preview->setObjectName(QStringLiteral("preview"));
	preview->setMinimumSize(280, 200);
	layout->addWidget(preview, 1);
	window.resize(850, 650);

	const auto showCard = [&] {
		const auto occasion = nextHoliday(QDate::currentDate());
		preview->setImage(makeCard(occasion));
		status->setText(
		    QStringLiteral("Открытка к %1")
		        .arg(occasion.date.toString(QStringLiteral("dd.MM.yyyy"))));
	};

	const auto loadImage = [&] {
		const QString path = imagePath->text();
		if (path.isEmpty() || !QDir::isAbsolutePath(path)) {
			status->setText(QStringLiteral("Введите полный путь к файлу."));
			return;
		}

		QImageReader reader(path);
		reader.setAutoTransform(true);
		const QImage image = reader.read();
		if (image.isNull()) {
			status->setText(
			    QStringLiteral("Не удалось открыть изображение. Проверьте путь "
				               "и формат файла."));
			return;
		}

		preview->setImage(image);
		status->setText(QStringLiteral("Изображение загружено (%1 × %2)")
		                    .arg(image.width())
		                    .arg(image.height()));
	};

	QObject::connect(loadButton, &QPushButton::clicked, &window, loadImage);
	QObject::connect(imagePath, &QLineEdit::returnPressed, &window, loadImage);
	QObject::connect(cardButton, &QPushButton::clicked, &window, showCard);

	showCard();
	window.show();
	return app.exec();
}
