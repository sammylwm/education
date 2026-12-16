#include <cstdio>
#include <clocale>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

/*Написать программу вычисления времени преодоления пловцом дистанции в
речной воде против течения с точностью до 2-го знака после запятой. Форма
ввода-вывода данных представлена ниже.
Скорости пловца и течения реки …. ….
Длина дистанции ….
Пловец преодолеет дистанцию длиной …. против течения скоростью… за
…. с.*/

bool readFloat(float& value) {
	string input;
	while (cin >> input) {
		char* end;
		errno = 0;
		float parsed = strtof(input.c_str(), &end);
		if (end != input.c_str() && *end == '\0' && errno != ERANGE && isfinite(parsed) && parsed >= 0) {
			value = parsed;
			return true;
		}
		printf("Ошибка: введите число типа float >= 0.\n");
	}
	return false;
}

int main() {
	setlocale(LC_ALL, "");
	float Vp, Vr, S;
	printf("Скорости пловца и течения реки ");
	if (!readFloat(Vp) || !readFloat(Vr)) return 1;
	printf("Длина дистанции ");
	if (!readFloat(S)) return 1;
	float V = Vp - Vr;
	float T = S/V;
	printf("Пловец преодолеет дистанцию длиной %.2f против течения скоростью %.2f за %.2f с.\n", S, V, T);

}
