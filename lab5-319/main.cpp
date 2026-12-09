#include <iostream>
#include <windows.h>
#include <cmath>		//підключення бібліотеки математичних функцій
#include <iomanip>		//для setprecision і setw
using namespace std;


// функція для введення цілого числа в межах від min до max
int input_int(string text, int min, int max)
{
	int value;
	while (true) {
		cout << text;
		if (!(cin >> value)) {			// перевірка на введення букви
			cout << "Невірний ввід. Будь ласка, введіть ціле число." << endl;
			cin.clear();				// очищення стану потоку
			cin.ignore(10000, '\n');	// ігнорування некоректного вводу
			continue;					// повернення на початок циклу
		}
		if (value < min || value > max) {	// перевірка на межі
			cout << "Число має бути від " << min << " до " << max << ". Спробуйте ще раз." << endl;
			continue;
		}
		return value;
	}
}

// функція для введення дійсного числа в межах від min до max
double input_double(string text, double min, double max)
{
	double value;
	while (true) {
		cout << text;
		if (!(cin >> value)) {			// перевірка на введення букви
			cout << "Невірний ввід. Будь ласка, введіть число." << endl;
			cin.clear();
			cin.ignore(10000, '\n');
			continue;
		}
		if (value < min || value > max) {
			cout << "Число має бути від " << min << " до " << max << ". Спробуйте ще раз." << endl;
			continue;
		}
		return value;
	}
}


// Завдання 1. Кількість точок, що потрапляють у фігуру заданого кольору
void task1()
{
	cout << "\nЗавдання 1. Кількість точок у фігурі заданого кольору" << endl;
	cout << "Варіант: Figure 7 (темно-зелений колір)" << endl;
	cout << "Область відділена прямими і колом" << endl << endl;

	double a, x, y;						//декларація змінних
	int n, count = 0;					// count - лічильник точок в області
	a = input_double("Введіть сторону квадрата - а: ", 0.000001, 1000000);	//Введення даних
	n = input_int("Введіть кількість точок n: ", 1, 1000);

	for (int i = 1; i <= n; i++) {		// параметризований цикл по всіх точках
		cout << "\nТочка " << i << endl;
		x = input_double("Введіть кординату точки x: ", -1000000, 1000000);
		y = input_double("Введіть кординату точки y: ", -1000000, 1000000);

		bool in_circle = x * x < (a / 2) * (a / 2) - (y + a / 2) * (y + a / 2);	// точка всередині кола
		if (x <= 0 && x >= -a / 2 && y >= 0 && y <= a / 2 && y <= x + a / 2) {		// 1 область - ліва половина даху
			count++;
		}
		else if (x <= 0 && x >= -a / 2 && y <= 0 && y >= -a / 2 && !in_circle) {	// 2 область - лівий верхній кут
			count++;
		}
		else if (x <= 0 && x >= -a / 2 && y <= -a / 2 && y >= -a && !in_circle && y <= x - a / 2) {	// 3 область - лівий нижній кут під діагоналлю
			count++;
		}
		else if (x >= 0 && x <= a / 2 && y <= -a / 2 && y >= -a && !in_circle) {	// 4 область - правий нижній кут
			count++;
		}
	}
	cout << "\nКількість точок у темно-зеленій області: " << count << "\n\n";	//Виведення результату
}


// функція для обчислення факторіалу m! = 1 * 2 * 3 * ... * m
double factorial(int m)
{
	double f = 1;
	for (int i = 2; i <= m; i++) {		// множимо всі числа від 2 до m
		f *= i;
	}
	return f;
}


// Завдання 2. Обчислити вираз -0.5 + (сума від k=0 до n (-1)^k * (-pi/2 + sqrt(x))^(2k) / (2k)!)^x
// і вивести кожен четвертий елемент (непарний варіант)
void task2()
{
	cout << "\nЗавдання 2. Обчислення виразу" << endl;
	cout << "Варіант: Series 25" << endl;
	cout << "S = -0.5 + ( сума(k=0..n) (-1)^k * (-pi/2 + sqrt(x))^(2k) / (2k)! )^x" << endl << endl;

	double x, t, u, sum, s;				//декларація змінних
	int n;
	x = input_double("Введіть x (x > 0): ", 0.000001, 1000000);	//Введення даних
	n = input_int("Введіть n (від 1 до 80): ", 1, 80);	// більше 80 факторіал не влазить у double

	const double PI = 3.14159265358979;
	t = -PI / 2 + sqrt(x);				// основа степеня
	sum = 0;
	cout << "\nКожен четвертий елемент:" << endl;
	for (int k = 0; k <= n; k++) {		// цикл від 0 до n крок +1
		u = pow(-1, k) * pow(t, 2 * k) / factorial(2 * k);	// елемент ряду за формулою
		sum += u;						// сума
		if ((k + 1) % 4 == 0) {			// номер елемента k+1, якщо ділиться на 4 - виводимо
			cout << "елемент " << k + 1 << ": " << u << endl;
		}
	}
	if (sum < 0) {						// від'ємне число не можна підносити до дробового степеня
		cout << "\nСума = " << sum << " менша за 0, вираз не можна обчислити" << "\n\n";
		return;
	}
	s = -0.5 + pow(sum, x);
	cout << "\nСума ряду: " << sum << endl;		//Виведення результату
	cout << "Результат S: " << s << "\n\n";
}


// Завдання 3. Дослідити ряд сума(n=1..нескінченність) (x^(2n) + n^x) / n! на збіжність
void task3()
{
	cout << "\nЗавдання 3. Дослідження ряду на збіжність" << endl;
	cout << "Варіант: Convergence 14" << endl;
	cout << "сума(n=1..нескінченність) (x^(2n) + n^x) / n!" << endl << endl;

	double x, e, g, u, sum;				//декларація змінних
	int M, n;
	x = input_double("Введіть x (від -5 до 5): ", -5, 5);			//Введення даних
	e = input_double("Введіть e (мале число, від 1e-20 до 1e-2): ", 1e-20, 1e-2);
	g = input_double("Введіть g (велике число, від 100 до 100000): ", 100, 100000);
	M = input_int("Введіть крок виведення M: ", 1, 1000);

	n = 1;
	u = (pow(x, 2 * n) + pow(n, x)) / factorial(n);	// перший член ряду за формулою
	sum = 0;

	cout << fixed << setprecision(15);
	// цикл з передумовою: поки |u| між e і g (n <= 170, бо 170! - найбільший факторіал, що влазить у double)
	while (fabs(u) >= e && fabs(u) <= g && n <= 170) {
		sum += u;						// підрахунок суми
		if (n == 1 || n % M == 0) {		// виводимо кожен M-й крок
			cout << "n = " << setw(4) << n << "   u = " << u << "   сума = " << sum << endl;
		}
		n++;
		u = (pow(x, 2 * n) + pow(n, x)) / factorial(n);	// підрахунок нового члена за формулою
	}
	if (fabs(u) < e) {					//Виведення результату
		cout << "\nРяд збігається. Сума: " << sum << endl;
	}
	else if (fabs(u) > g) {
		cout << "\nРяд розбігається, |u| > g на кроці " << n << endl;
	}
	else {
		cout << "\nДосягнуто n = 170, далі факторіал не можна порахувати" << endl;
	}
	cout << "Кількість членів: " << n - 1 << "\n\n";
	cout.unsetf(ios::fixed);
	cout << setprecision(6);
}


int main()
{
	// створення виведення українських символів
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	short menu;							//декларація змінних
	bool exit = true;
	while (exit) {
		cout << "Виберіть завдання (1, 2 або 3) щоб вийти натисніть 4: ";
		if (!(cin >> menu)) {
			cout << "Невірний ввід. Будь ласка, введіть число." << endl;
			cin.clear();				// очищення стану потоку
			cin.ignore(10000, '\n');	// ігнорування некоректного вводу
			continue;					// повернення на початок циклу
		}

		switch (menu) {					//вибір завдання
		case 1:
			task1();
			break;

		case 2:
			task2();
			break;

		case 3:
			task3();
			break;

		case 4:
			exit = false;
			break;

		default:
			cout << "Невірний вибір. Спробуйте ще раз." << endl;
			break;
		}
	}
	return 0;
}