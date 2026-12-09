#include <iostream>
#include <windows.h>
using namespace std;


// оголошення функцій

// Proc18. обчислює опір R двох паралельно з'єднаних резисторів R1 і R2
// R1, R2 - вхідні параметри, R - вихідний параметр (передається за посиланням)
void ResistorParallel(double R1, double R2, double& R);

// Proc16. обчислює об'єм V і площу поверхні S кулі радіуса R (пі = 3.14)
// R - вхідний параметр, V і S - вихідні параметри (за посиланням)
void SphereVS(double R, double& V, double& S);

// введення дійсного числа з перевіркою на коректність і на діапазон [min, max]
// повертає true, якщо число введене правильно, і false, якщо ні
bool in_double(double& p, double min, double max);

// Integer16. введення тризначного числа з перевіркою на коректність
// повертає true, якщо число введене правильно, і false, якщо ні
bool in_num(int& pNum);

// Integer16. підрахунок числа з переставленими цифрами десятків і одиниць
int swap_digits(int pNum);

// Integer16. виведення результату в консоль
void out_res(int pRes);

// процедури для кожного завдання (функції без параметрів)
void task_Proc18();		// задача Proc18 цілком
void task_Proc16();		// задача Proc16 цілком
void task_Int16();		// задача Integer16 цілком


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
			task_Proc18();
			break;

		case 2:
			task_Proc16();
			break;

		case 3:
			task_Int16();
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


// визначення функцій

void ResistorParallel(double R1, double R2, double& R)
{
	R = (R1 * R2) / (R1 + R2);			// формула паралельного з'єднання
}

void SphereVS(double R, double& V, double& S)
{
	V = 4.0 / 3.0 * 3.14 * R * R * R;	// об'єм кулі
	S = 4 * 3.14 * R * R;				// площа поверхні кулі
}

bool in_double(double& p, double min, double max)
{
	cin >> p;
	if (cin.fail()) {					// перевірка на введення букви
		cin.clear();					// очищення стану потоку
		cin.ignore(10000, '\n');		// ігнорування некоректного вводу
		cout << "Помилка! Потрібно ввести число." << endl;
		return false;
	}
	if (p < min || p > max) {			// перевірка на діапазон
		cin.ignore(10000, '\n');		// викидаємо решту рядка
		cout << "Помилка! Число має бути від " << min << " до " << max << "." << endl;
		return false;
	}
	return true;
}

bool in_num(int& pNum)
{
	cout << "Введіть тризначне число: ";
	cin >> pNum;
	if (cin.fail()) {					// перевірка на введення букви
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Помилка! Вводьте тільки цифри." << endl;
		return false;
	}
	if (pNum < 100 || pNum > 999) {		// перевірка на тризначність числа
		cin.ignore(10000, '\n');
		cout << "Введене число не є тризначним." << endl;
		return false;
	}
	return true;
}

int swap_digits(int pNum)
{
	int num_100 = pNum / 100;			// цифра сотень
	int num_10 = (pNum % 100) / 10;		// цифра десятків
	int num_1 = pNum % 10;				// цифра одиниць
	return num_100 * 100 + num_1 * 10 + num_10;		// міняємо місцями десятки і одиниці
}

void out_res(int pRes)
{
	cout << "Отримане число: " << pRes << "\n\n";
}


void task_Proc18()	
{
	cout << "\nЗавдання 1.1. Варіант: Proc 18" << endl;
	cout << "	Обчислити опір двох паралельно з'єднаних резисторів R = (R1 * R2) / (R1 + R2)" << endl;
	cout << "	для трьох пар резисторів (опір від 0 до 100 Ом)." << endl << endl;

	double r1, r2, r3, r4, r5, r6;		//декларація змінних (три пари резисторів)
	double res;							// результат

	cout << "Пара 1. Введіть R1 і R2: ";		//Введення даних
	if (!in_double(r1, 0.001, 100) || !in_double(r2, 0.001, 100)) return;	// при помилці розрахунок не виконуємо
	cout << "Пара 2. Введіть R1 і R2: ";
	if (!in_double(r3, 0.001, 100) || !in_double(r4, 0.001, 100)) return;
	cout << "Пара 3. Введіть R1 і R2: ";
	if (!in_double(r5, 0.001, 100) || !in_double(r6, 0.001, 100)) return;

	ResistorParallel(r1, r2, res);		// виклик функції для кожної пари і виведення результату
	cout << "\nОпір пари 1: " << res << " Ом" << endl;
	ResistorParallel(r3, r4, res);
	cout << "Опір пари 2: " << res << " Ом" << endl;
	ResistorParallel(r5, r6, res);
	cout << "Опір пари 3: " << res << " Ом" << "\n\n";
}

void task_Proc16()
{
	cout << "\nЗавдання 1.2. Варіант: Proc 16" << endl;
	cout << "	Обчислити об'єм V = (4/3) * pi * R^3 і площу поверхні S = 4 * pi * R^2" << endl;
	cout << "	для трьох куль (pi = 3.14, радіус від 0 до 100)." << endl << endl;

	double R1, R2, R3;					//декларація змінних (радіуси трьох куль)
	double V, S;						// об'єм і площа

	cout << "Введіть радіус першої кулі: ";		//Введення даних
	if (!in_double(R1, 0.001, 100)) return;		// при помилці розрахунок не виконуємо
	cout << "Введіть радіус другої кулі: ";
	if (!in_double(R2, 0.001, 100)) return;
	cout << "Введіть радіус третьої кулі: ";
	if (!in_double(R3, 0.001, 100)) return;

	SphereVS(R1, V, S);					// виклик функції для кожної кулі і виведення результату
	cout << "\nКуля 1: V = " << V << ", S = " << S << endl;
	SphereVS(R2, V, S);
	cout << "Куля 2: V = " << V << ", S = " << S << endl;
	SphereVS(R3, V, S);
	cout << "Куля 3: V = " << V << ", S = " << S << "\n\n";
}

void task_Int16()
{
	cout << "\nЗавдання 2. Варіант: Integer 16" << endl;
	cout << "	Дано тризначне число. Вивести число, отримане при перестановці" << endl;
	cout << "	цифр десятків і одиниць вихідного числа (наприклад, 123 перейде в 132)." << endl << endl;

	int num;							//декларація змінної
	if (!in_num(num)) {					//Введення даних, якщо дані некоректні - розрахунок не виконуємо
		cout << "Розрахунок не виконано.\n\n";
	}
	else {
		out_res(swap_digits(num));		// підрахунок і виведення результату
	}
}