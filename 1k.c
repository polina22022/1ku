#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <math.h>
#include <locale.h>


double fa(double x);

double integral(double a, double b, int n);
double find_x_for_y(double y, double a, double b, double prec);
double second_derivative(double x, double h);

int main() {
	int choice, n, step;
	setlocale(LC_ALL, "RUS");
	double x, a, b, Y, h, prec;
	do {
		printf("                                                    Анализ функции\n            ");
		printf("\nВыберите операцию:\n");
		printf("1. Значение в точке\n");
		printf("2. Таблица значений\n");
		printf("3. Вычисление интеграла\n");
		printf("4. Поиск x при заданном Y\n");
		printf("5. Вторая производная в точке\n");
		printf("0. Выход\n");
		printf("Ваш выбор: ");
		scanf("%d", &choice);


		switch (choice) {
		case 1:
			printf("Введите x: ");
			scanf("%lf", &x);
			printf("f(%.4f) = %.4f\n", x, fa(x));
			break;
		case 2:
			printf("Введите интервал [a, b]:\n");
			printf("a = ");
			scanf("%lf", &a);
			printf("b = ");
			scanf("%lf", &b);
			printf("Введите количество точек: ");
			scanf("%d", &step);
			printf("|  x     |  f(x)    |\n");
			double step_size = (b - a) / (step - 1) ;
			for (int i = 0; i < step; i++) {
				double x = a + i * step_size;
				printf("| %.4f | %.4f |\n", x, fa(x));
			}
			break;
		case 3:
			printf("Введите интервал [a, b]:\n");
			printf("Левая граница интервала a: ");
			scanf("%lf", &a);
			printf("Правая граница интервала b: ");
			scanf("%lf", &b);
			printf("Количество отрезков n: ");
			scanf("%d", &n);
			printf("Значение интеграла = %.6f\n", integral(a, b, n));
			break;
		case 4:
			printf("Введите значение Y:");
			scanf("%lf", &Y);
			printf("Введите интервал [a, b]:\n ");
			printf("a = ");
			scanf("%lf", &a);
			printf("b = ");
			scanf("%lf", &b);
			printf("Точность совпадения:\n ");
			scanf("%lf", &prec);
			find_x_for_y(Y, a, b, prec);
			printf("При Y=%.4f найден x=%.6f, f(x)=%.4f\n", find_x_for_y(Y, a, b, prec));
			break;
		case 5:
			printf("Введите точку x: ");
			scanf("%lf", &x);
			double h = 0.001;
			printf("Вторая производная в x=%.4f равна примерно %.4f\n", x, second_derivative(x, h));
			break;
		case 0:
			printf("Выход.\n");
			break;
		default:
			printf("Некорректный выбор.\n");
		}

	}

	while (choice != 0);
}
	double fa(double x) {
		double y;
		double sum = 0;
		if (x < -1) {
			y = 1 / sqrt(1 - x);
		}
		else if (x >= -1 && x < 0) {
			y = tanh(pow(x, 2));
		}
		else if (x > 0 && x < 2) {
			y = log(1 + 2 * x) / x;
		}
		else {
			for (int n = 0; n <= 6; ++n)
			{
				double k = pow(x, 2 * n);
				long long factorial = 1;
				for (int i = 1; i <= 2 * n; i++) {
					factorial *= i;
				}
				double d = factorial * (n + 1);
				sum += k / d;
			}
			y = sum;
		}
		return y;
	}
	double integral(double a, double b, int n) {
		double step = (b - a) / n;
		double sum = 0;
		for (int i = 0; i < n; i++) {
			double x = a + i * step;
			sum = sum + fa(x);
		}
		return sum * step;

	}
	double find_x_for_y(double y, double a, double b, double prec) {
		double step = 0.001;
		for (double x = a; x <= b; x += step) {
			if (fabs(fa(x) - y) < prec) {
				printf("Приблизительно x = %.6f, так как f(%.6f) = %.6f\n", x, x, fa(x));
				return x;
			}
		}
	}
		double second_derivative(double x, double h) {

			return (fa(x + h) - 2 * fa(x) + fa(x - h)) / (h * h);
		}
