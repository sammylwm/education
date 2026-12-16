#include <clocale>
#include <cmath>
#include <iostream>
using namespace std;

int findZone(double x, double y) {
	double circle = x * x + y * y;
	double smallCircle = x * x + (y - 0.5) * (y - 0.5);
	double cubic = -(x - 1) * (x - 1) * (x - 1);
	double line = x - 2;
	bool inside = circle <= 4;
	bool outside = circle >= 4;
	bool smallInside = smallCircle <= 0.25;
	bool smallOutside = smallCircle >= 0.25;
	bool left = x <= 0;
	bool right = x >= 0;
	bool upper = y >= 0;
	bool lower = y <= 0;
	bool aboveCubic = y >= cubic;
	bool belowCubic = y <= cubic;
	bool aboveLine = y >= line;
	bool belowLine = y <= line;
	bool aboveParabola = x + y * y >= 0;
	bool belowParabola = x + y * y <= 0;
	bool zones[] = {
	    false,
	    outside && right && lower && belowCubic,
	    outside && right && lower && aboveCubic,
	    outside && right && upper && belowLine,
	    outside && right && upper && aboveLine,
	    outside && left && upper && aboveParabola && aboveCubic,
	    outside && left && upper && aboveParabola && belowCubic,
	    outside && left && upper && belowParabola,
	    outside && left && lower && aboveLine,
	    outside && left && lower && belowLine,
	    inside && left && lower,
	    inside && smallOutside && left && upper && belowParabola,
	    inside && smallOutside && left && upper && aboveParabola && belowCubic,
	    inside && smallOutside && left && upper && aboveParabola && aboveCubic,
	    inside && smallOutside && right && upper,
	    smallInside && right && belowCubic,
	    smallInside && right && aboveCubic,
	    smallInside && left && belowParabola,
	    smallInside && left && aboveParabola,
	    inside && right && lower && aboveLine && belowCubic,
	    inside && right && lower && belowLine && belowCubic,
	    inside && right && lower && belowLine && aboveCubic,
	    inside && right && lower && aboveLine && aboveCubic};
	for (int zone = 22; zone >= 1; --zone) {
		if (zones[zone])
			return zone;
	}
	return 0;
}

int main() {
	setlocale(LC_ALL, "RUS");
	double x, y;
	cout << "Введите координаты x y: ";
	if (!(cin >> x >> y) || !isfinite(x) || !isfinite(y)) {
		cerr << "Некорректные координаты\n";
		return 1;
	}
	cout << "Зона " << findZone(x, y) << '\n';
}
