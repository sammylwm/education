#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDateTime>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>
#include <array>
#include <cmath>
#include <random>
#include <vector>

constexpr int sampleRate = 5;
constexpr int historySeconds = 120;
constexpr int capacity = historySeconds * sampleRate + 1;

enum class Filter { Mean, Trailing, Centered, Median };

class Plot : public QWidget {
  public:
	void append(float value) {
		samples[next] = value;
		next = (next + 1) % capacity;
		update();
	}

	void configure(int from, int to, int scale, int stride, int depth,
	               Filter filter, bool filterEnabled) {
		this->from = from * sampleRate;
		this->to = to * sampleRate;
		this->scale = scale;
		this->stride = stride;
		this->depth = depth;
		this->filter = filter;
		this->filterEnabled = filterEnabled;
		update();
	}

  protected:
	void paintEvent(QPaintEvent *) override {
		QPainter painter(this);
		painter.setRenderHint(QPainter::Antialiasing);
		painter.fillRect(rect(), palette().base());
		const QRectF area = QRectF(rect()).adjusted(62, 42, -24, -58);
		const QColor foreground = palette().color(QPalette::Text);
		const QColor grid = palette().color(QPalette::Mid);
		const QColor raw(43, 125, 222);
		const QColor processed(225, 105, 35);

		painter.setPen(foreground);
		painter.drawText(QPointF(area.left(), 22), QStringLiteral("Значение"));
		painter.setPen(raw);
		painter.drawText(QPointF(area.left() + 110, 22),
		                 QStringLiteral("Исходные данные"));
		if (filterEnabled) {
			painter.setPen(processed);
			painter.drawText(QPointF(area.left() + 265, 22),
			                 QStringLiteral("После обработки"));
		}

		for (int i = 0; i <= 4; ++i) {
			const qreal y = area.top() + area.height() * i / 4;
			const qreal x = area.left() + area.width() * i / 4;
			painter.setPen(grid);
			painter.drawLine(QPointF(area.left(), y), QPointF(area.right(), y));
			painter.drawLine(QPointF(x, area.top()), QPointF(x, area.bottom()));
			painter.setPen(foreground);
			painter.drawText(QRectF(0, y - 10, 54, 20),
			                 Qt::AlignRight | Qt::AlignVCenter,
			                 QString::number(scale - scale * i / 2.0));
			const double seconds = (from - (from - to) * i / 4.0) / sampleRate;
			painter.drawText(QRectF(x - 25, area.bottom() + 5, 50, 20),
			                 Qt::AlignCenter, QString::number(seconds));
		}
		painter.drawText(QRectF(0, area.bottom() + 29, width(), 22),
		                 Qt::AlignCenter,
		                 QStringLiteral("Время до последнего измерения, с"));

		const float mean = filterEnabled && filter == Filter::Mean
		                       ? aggregate(to, from, false)
		                       : 0.0f;
		QPainterPath rawPath;
		QPainterPath filteredPath;
		for (int age = from;; age = std::max(to, age - stride)) {
			const qreal x =
			    area.left() + area.width() * (from - age) / (from - to);
			const auto point = [&](float value) {
				return QPointF(x, area.center().y() -
				                      area.height() * value / (2 * scale));
			};
			if (age == from) {
				rawPath.moveTo(point(at(age)));
			} else {
				rawPath.lineTo(point(at(age)));
			}
			if (filterEnabled) {
				const auto filteredPoint = point(filteredAt(age, mean));
				if (age == from) {
					filteredPath.moveTo(filteredPoint);
				} else {
					filteredPath.lineTo(filteredPoint);
				}
			}
			if (age == to) {
				break;
			}
		}

		painter.setClipRect(area.adjusted(-1, -1, 1, 1));
		painter.setPen(QPen(raw, 1.5));
		painter.drawPath(rawPath);
		if (filterEnabled) {
			painter.setPen(QPen(processed, 2));
			painter.drawPath(filteredPath);
		}
	}

  private:
	float at(int age) const {
		return samples[(next + capacity - 1 - age) % capacity];
	}

	float aggregate(int first, int last, bool median) const {
		first = std::max(0, first);
		last = std::min(capacity - 1, last);
		const int count = last - first + 1;
		if (!median) {
			float sum = 0.0f;
			for (int age = first; age <= last; ++age) {
				sum += at(age);
			}
			return sum / count;
		}
		std::vector<float> values;
		values.reserve(count);
		for (int age = first; age <= last; ++age) {
			values.push_back(at(age));
		}
		auto middle = values.begin() + count / 2;
		std::nth_element(values.begin(), middle, values.end());
		if (count % 2 != 0) {
			return *middle;
		}
		return (*std::max_element(values.begin(), middle) + *middle) / 2;
	}

	float filteredAt(int age, float mean) const {
		switch (filter) {
		case Filter::Mean:
			return mean;
		case Filter::Trailing:
			return aggregate(age, age + depth - 1, false);
		case Filter::Centered:
			return aggregate(age - (depth - 1) / 2, age + depth / 2, false);
		case Filter::Median:
			return aggregate(age, age + depth - 1, true);
		}
		return mean;
	}

	std::array<float, capacity> samples{};
	int next = 0;
	int from = 20 * sampleRate;
	int to = 0;
	int scale = 100;
	int stride = 1;
	int depth = 5;
	Filter filter = Filter::Trailing;
	bool filterEnabled = true;
};

int main(int argc, char *argv[]) {
	QApplication app(argc, argv);
	QWidget window;
	window.setWindowTitle(QStringLiteral("Визуализация данных измерений"));
	auto *layout = new QVBoxLayout(&window);
	auto *settings = new QHBoxLayout;
	auto *range = new QFormLayout;
	auto *processing = new QFormLayout;
	settings->addLayout(range);
	settings->addLayout(processing);
	layout->addLayout(settings);

	const auto spin = [&](QFormLayout *form, const QString &label, int min,
	                      int max, int value) {
		auto *box = new QSpinBox(&window);
		box->setRange(min, max);
		box->setValue(value);
		form->addRow(label, box);
		return box;
	};
	auto *from = spin(range, QStringLiteral("Начало диапазона, с назад"), 1,
	                  historySeconds, 20);
	auto *to = spin(range, QStringLiteral("Конец диапазона, с назад"), 0,
	                historySeconds - 1, 0);
	auto *scale = spin(range, QStringLiteral("Предел по Y (±)"), 10, 100, 100);

	auto *filterEnabled =
	    new QCheckBox(QStringLiteral("Включить фильтр"), &window);
	filterEnabled->setChecked(false);
	processing->addRow(filterEnabled);

	auto *filter = new QComboBox(&window);
	filter->addItems(
	    {QStringLiteral("Выборочное среднее"),
		 QStringLiteral("Скользящее среднее по последним значениям"),
		 QStringLiteral("Центрированное скользящее среднее"),
		 QStringLiteral("Медианный фильтр")});
	filter->setCurrentIndex(static_cast<int>(Filter::Trailing));
	processing->addRow(QStringLiteral("Обработка"), filter);
	auto *depth =
	    spin(processing, QStringLiteral("Глубина, отсчётов"), 1, capacity, 5);

	auto *frequency = new QComboBox(&window);
	for (int stride : {1, 2, 5, 10}) {
		frequency->addItem(QStringLiteral("%1 Гц").arg(
		                       QLocale().toString(double(sampleRate) / stride)),
		                   stride);
	}
	processing->addRow(QStringLiteral("Частота отображения"), frequency);

	auto *plot = new Plot;
	plot->setMinimumSize(440, 280);
	layout->addWidget(plot, 1);

	auto *actions = new QHBoxLayout;
	auto *pause = new QPushButton(QStringLiteral("Пауза"), &window);
	auto *save = new QPushButton(QStringLiteral("Сохранить график"), &window);
	auto *status =
	    new QLabel(QStringLiteral("Генерация данных, 5 Гц"), &window);
	status->setWordWrap(true);
	actions->addWidget(pause);
	actions->addWidget(save);
	actions->addWidget(status, 1);
	layout->addLayout(actions);

	const auto configure = [&] {
		from->setMinimum(to->value() + 1);
		to->setMaximum(from->value() - 1);
		const auto method = static_cast<Filter>(filter->currentIndex());
		const bool enabled = filterEnabled->isChecked();
		filter->setEnabled(enabled);
		depth->setEnabled(enabled && method != Filter::Mean);
		plot->configure(from->value(), to->value(), scale->value(),
		                frequency->currentData().toInt(), depth->value(),
		                method, enabled);
	};
	for (auto *box : {from, to, scale, depth}) {
		QObject::connect(box, &QSpinBox::valueChanged, &window, configure);
	}
	QObject::connect(filterEnabled, &QCheckBox::toggled, &window, configure);
	QObject::connect(filter, &QComboBox::currentIndexChanged, &window,
	                 configure);
	QObject::connect(frequency, &QComboBox::currentIndexChanged, &window,
	                 configure);
	configure();

	QTimer timer;
	timer.setTimerType(Qt::PreciseTimer);
	timer.setInterval(1000 / sampleRate);
	std::mt19937 generator(std::random_device{}());
	std::normal_distribution<float> normal(0.0f, 18.0f);
	std::uniform_real_distribution<float> uniform(-25.0f, 25.0f);
	float phase = 0.0f;

	QObject::connect(&timer, &QTimer::timeout, &window, [&] {
		const float signal =
		    55.0f * std::sin(phase) + 12.0f * std::sin(3.0f * phase);
		const float noise = (normal(generator) + uniform(generator)) / 2.0f;
		plot->append(std::clamp(signal + noise, -100.0f, 100.0f));
		phase = std::fmod(phase + 0.09f, 6.2831853f);
	});
	QObject::connect(pause, &QPushButton::clicked, &window, [&] {
		if (timer.isActive()) {
			timer.stop();
			pause->setText(QStringLiteral("Продолжить"));
			status->setText(QStringLiteral("Генерация приостановлена"));
		} else {
			timer.start();
			pause->setText(QStringLiteral("Пауза"));
			status->setText(QStringLiteral("Генерация данных, 5 Гц"));
		}
	});
	QString saveDirectory = QDir::homePath();
	QObject::connect(save, &QPushButton::clicked, &window, [&] {
		const QPixmap snapshot = plot->grab();
		const QString directory = QFileDialog::getExistingDirectory(
		    &window, QStringLiteral("Папка для графика"), saveDirectory);
		if (directory.isEmpty()) {
			return;
		}
		saveDirectory = directory;
		const QString stem = QDateTime::currentDateTime().toString(
		    QStringLiteral("'graph_'yyyyMMdd_HHmmss_zzz"));
		QString path = QDir(directory).filePath(stem + QStringLiteral(".png"));
		for (int suffix = 1; QFileInfo::exists(path); ++suffix) {
			path = QDir(directory).filePath(
			    QStringLiteral("%1_%2.png").arg(stem).arg(suffix));
		}
		status->setText(snapshot.save(path, "PNG")
		                    ? QStringLiteral("Сохранено: %1").arg(path)
							: QStringLiteral("Не удалось сохранить график."));
	});

	window.resize(940, 620);
	window.show();
	timer.start();
	return app.exec();
}
