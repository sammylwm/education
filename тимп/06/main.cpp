#include <QApplication>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QRandomGenerator>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <algorithm>
#include <cmath>

class InputArea : public QLabel {
  public:
	InputArea() {
		setFixedSize(600, 400);
		setAlignment(Qt::AlignCenter);
		setFrameStyle(QFrame::Box);
		setFocusPolicy(Qt::StrongFocus);
		setMouseTracking(true);
		refresh();
	}

  protected:
	void mouseMoveEvent(QMouseEvent *event) override {
		position = event->position().toPoint();
		refresh();
	}

	void mousePressEvent(QMouseEvent *event) override {
		setFocus();
		mouseMoveEvent(event);
	}

	void keyPressEvent(QKeyEvent *event) override {
		key = QString::number(event->key());
		refresh();
	}

  private:
	QPoint position;
	QString key = "нет";

	void refresh() {
		setText(QString("Координаты мыши: %1, %2\nКод клавиши Qt: %3")
		            .arg(position.x())
		            .arg(position.y())
		            .arg(key));
	}
};

class BallField : public QWidget {
  public:
	explicit BallField(bool pingPong) : pingPong(pingPong) {
		setFixedSize(fieldWidth, fieldHeight);
		setMouseTracking(true);
		setFocusPolicy(Qt::StrongFocus);
		timer.setTimerType(Qt::PreciseTimer);
		timer.setInterval(10);
		connect(&timer, &QTimer::timeout, this, [this] { step(); });
	}

	void start() {
		if (!launched) {
			launch(QPointF(fieldWidth / 2, fieldHeight / 2));
		}
		setFocus();
		timer.start();
	}

	void stop() { timer.stop(); }

  protected:
	void paintEvent(QPaintEvent *) override {
		QPixmap picture(size());
		picture.fill(pingPong ? QColor("#176653") : QColor("#e8eef5"));

		QPainter painter(&picture);
		painter.setRenderHint(QPainter::Antialiasing);
		painter.setPen(QPen(pingPong ? Qt::white : Qt::darkGray, 2));
		painter.drawRect(rect().adjusted(1, 1, -2, -2));

		if (pingPong) {
			painter.drawLine(fieldWidth / 2, 1, fieldWidth / 2,
			                 fieldHeight - 2);
			painter.fillRect(leftPaddle(), QColor("#f5cb69"));
			painter.fillRect(rightPaddle(), QColor("#a9dcff"));
		}

		painter.setPen(Qt::NoPen);
		painter.setBrush(pingPong ? Qt::white : QColor("#3869ad"));
		painter.drawEllipse(ball, radius, radius);
		painter.end();

		QPainter screen(this);
		screen.drawPixmap(0, 0, picture);
	}

	void mousePressEvent(QMouseEvent *event) override {
		setFocus();
		if (!pingPong && event->button() == Qt::LeftButton) {
			const QPointF click = event->position();
			launch(
			    QPointF(std::clamp(click.x(), radius, fieldWidth - radius),
				        std::clamp(click.y(), radius, fieldHeight - radius)));
			timer.start();
			update();
		}
	}

	void mouseMoveEvent(QMouseEvent *event) override {
		if (pingPong) {
			setTarget(event->position().y());
		}
	}

	void keyPressEvent(QKeyEvent *event) override {
		if (pingPong && event->key() == Qt::Key_Up) {
			setTarget(rightTarget - 18);
		} else if (pingPong && event->key() == Qt::Key_Down) {
			setTarget(rightTarget + 18);
		} else {
			QWidget::keyPressEvent(event);
		}
	}

  private:
	static constexpr int fieldWidth = 600;
	static constexpr int fieldHeight = 400;
	static constexpr double radius = 15;
	static constexpr double paddleHalf = 25;
	static constexpr double paddleWidth = 12;
	static constexpr double baseSpeed = 3;

	bool pingPong;
	bool launched = false;
	QTimer timer;
	QPointF ball{fieldWidth / 2, fieldHeight / 2};
	QPointF velocity;
	double leftY = paddleHalf;
	double rightY = fieldHeight / 2;
	double rightTarget = rightY;
	int phase = 0;

	QRectF leftPaddle() const {
		return QRectF(0, leftY - paddleHalf, paddleWidth, 2 * paddleHalf);
	}

	QRectF rightPaddle() const {
		return QRectF(fieldWidth - paddleWidth, rightY - paddleHalf,
		              paddleWidth, 2 * paddleHalf);
	}

	void setTarget(double y) {
		rightTarget = std::clamp(y, paddleHalf, fieldHeight - paddleHalf);
	}

	void launch(const QPointF &position) {
		const double angle =
		    QRandomGenerator::global()->generateDouble() * 6.283185307179586;
		ball = position;
		velocity =
		    QPointF(baseSpeed * std::cos(angle), baseSpeed * std::sin(angle));
		launched = true;
	}

	void bounceWalls(double &position, double &speed, double limit) {
		if (position < radius) {
			position = radius + (radius - position);
			speed = std::abs(speed);
		} else if (position > limit - radius) {
			position = limit - radius - (position - (limit - radius));
			speed = -std::abs(speed);
		}
	}

	void bouncePaddle(const QRectF &paddle, double paddleSpeed,
	                  double direction) {
		const double face = direction > 0 ? paddle.right() : paddle.left();
		const double distance = (ball.x() - face) * direction;
		if (direction * velocity.x() >= 0 || distance < 0 ||
		    distance > radius) {
			return;
		}

		const double nearestY =
		    std::clamp(ball.y(), paddle.top(), paddle.bottom());
		const double dx = ball.x() - face;
		const double dy = ball.y() - nearestY;
		if (dx * dx + dy * dy > radius * radius) {
			return;
		}

		const double contact = std::clamp(
		    (ball.y() - paddle.center().y()) / paddleHalf, -1.0, 1.0);
		const double relativeSpeed =
		    std::hypot(velocity.x(), velocity.y() - paddleSpeed);
		const double angle = contact * 0.9;
		velocity = QPointF(direction * relativeSpeed * std::cos(angle),
		                   relativeSpeed * std::sin(angle) + paddleSpeed);
		ball.setX(face + direction * radius);
	}

	void step() {
		const double oldLeft = leftY;
		const double oldRight = rightY;
		if (pingPong) {
			phase = (phase + 1) % 400;
			const int travel = std::min(phase, 400 - phase);
			leftY = paddleHalf + (fieldHeight - 2 * paddleHalf) * travel / 200;
			rightY += std::clamp(rightTarget - rightY, -4.0, 4.0);
		}

		const int steps =
		    1 + static_cast<int>(std::hypot(velocity.x(), velocity.y()) / 5);
		for (int i = 0; i < steps; ++i) {
			ball += velocity / steps;
			bounceWalls(ball.ry(), velocity.ry(), fieldHeight);

			if (!pingPong) {
				bounceWalls(ball.rx(), velocity.rx(), fieldWidth);
				continue;
			}

			bouncePaddle(leftPaddle(), leftY - oldLeft, 1);
			bouncePaddle(rightPaddle(), rightY - oldRight, -1);

			if (ball.x() < -radius || ball.x() > fieldWidth + radius) {
				launch(QPointF(fieldWidth / 2, fieldHeight / 2));
				break;
			}
		}

		update();
	}
};

QWidget *makeAnimationTab(bool pingPong) {
	auto *page = new QWidget;
	auto *layout = new QVBoxLayout(page);
	auto *buttons = new QHBoxLayout;
	auto *start = new QPushButton("Старт");
	auto *stop = new QPushButton("Стоп");
	auto *field = new BallField(pingPong);
	auto *hint =
	    new QLabel(pingPong ? "Правая бита управляется мышью или стрелками."
		                    : "Щёлкните по полю, чтобы запустить мяч.");

	buttons->addWidget(start);
	buttons->addWidget(stop);
	buttons->addStretch();
	layout->addLayout(buttons);
	layout->addWidget(field, 0, Qt::AlignHCenter);
	layout->addWidget(hint);

	QObject::connect(start, &QPushButton::clicked, field, &BallField::start);
	QObject::connect(stop, &QPushButton::clicked, field, &BallField::stop);

	return page;
}

int main(int argc, char *argv[]) {
	QApplication app(argc, argv);
	QTabWidget window;
	window.setWindowTitle("Лабораторная работа № 6");

	auto *inputPage = new QWidget;
	auto *inputLayout = new QVBoxLayout(inputPage);
	inputLayout->addWidget(new InputArea, 0, Qt::AlignCenter);
	inputLayout->addWidget(new QLabel("Щёлкните по полю и нажмите клавишу."));

	window.addTab(makeAnimationTab(true), "Ping Pong");
	window.addTab(inputPage, "Мышь и клавиатура");
	window.addTab(makeAnimationTab(false), "Отскоки мяча");
	window.setFixedSize(window.sizeHint());
	window.show();
	return app.exec();
}
