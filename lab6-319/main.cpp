#include <iostream>
#include <windows.h>
#include <string>
using namespace std;

const int N = 50;						// максимальний розмір масиву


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

// функція для введення дійсного числа
double input_double(string text)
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
		return value;
	}
}


//введення цілочисельного масиву з n елементів
void input_int_array(int arr[N], int n)
{
	for (int i = 0; i < n; i++) {
		arr[i] = input_int("Елемент " + to_string(i + 1) + ": ", -1000000, 1000000);
	}
}

//введення дійсного масиву, спочатку вводимо кількість елементів
void input_double_array(double arr[N], int& n)
{
	n = input_int("Кількість елементів (від 2 до 50): ", 2, N);
	for (int i = 0; i < n; i++) {
		arr[i] = input_double("Елемент " + to_string(i + 1) + ": ");
	}
}

//виведення цілочисельного масиву в рядок
void output_int_array(const int arr[N], const int n)
{
	for (int i = 0; i < n; i++) {
		cout << arr[i] << " ";
	}
	cout << endl;
}

//виведення дійсного масиву в рядок
void output_double_array(const double arr[N], const int n)
{
	for (int i = 0; i < n; i++) {
		cout << arr[i] << " ";
	}
	cout << endl;
}


//пошук номера останнього елемента, для якого A1 < AK < A10
//повертає 0, якщо таких елементів немає
int last_between(const int arr[N], const int n)
{
	for (int i = n - 2; i >= 1; i--) {			// йдемо з кінця, перший і останній не перевіряємо
		if (arr[0] < arr[i] && arr[i] < arr[n - 1]) {
			return i + 1;						// номер елемента (нумерація з 1)
		}
	}
	return 0;									// таких елементів немає
}

//циклічний зсув масиву вліво на одну позицію (без допоміжного масиву)
void shift_left(double arr[N], const int n)
{
	double first = arr[0];						// запам'ятовуємо перший елемент
	for (int i = 0; i < n - 1; i++) {
		arr[i] = arr[i + 1];					// зсуваємо кожен елемент на одну позицію вліво
	}
	arr[n - 1] = first;							// перший елемент стає останнім
}


// Завдання 1. Array 19
void task1()
{
	cout << "\nЗавдання 1. Аналіз елементів масиву" << endl;
	cout << "Варіант: Array 19" << endl;
	cout << "	Дан цілочисельний масив A розміру 10. Вивести порядковий номер останнього" << endl;
	cout << "	з тих його елементів AK, які задовольняють нерівності A1 < AK < A10." << endl;
	cout << "	Якщо таких елементів немає, то вивести 0." << endl << endl;

	int array[N];						//декларація масиву
	int n = 10;							// розмір масиву за умовою
	int k;
	input_int_array(array, n);			//Введення даних
	cout << "\nМасив: ";
	output_int_array(array, n);			//виведення масиву
	k = last_between(array, n);			//Виконання основної задачі
	cout << "Номер останнього елемента, для якого A1 < AK < A10: " << k << "\n\n";	//Виведення результату
}


// Завдання 2. Array 84
void task2()
{
	cout << "\nЗавдання 2. Перетворення масиву" << endl;
	cout << "Варіант: Array 84" << endl;
	cout << "	Дан масив розміру N. Здійснити циклічний зсув елементів масиву вліво" << endl;
	cout << "	на одну позицію (AN перейде в AN-1, AN-1 - в AN-2, ..., A1 - в AN)." << endl << endl;

	double array[N];					//декларація масиву
	int n;								// кількість елементів
	input_double_array(array, n);		//Введення даних
	cout << "\nЗаданий масив: ";
	output_double_array(array, n);
	shift_left(array, n);				//Виконання основної задачі
	cout << "Змінений масив: ";			//Виведення результату
	output_double_array(array, n);
	cout << "\n\n";
}


int main()
{
	// створення виведення українських символів
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	short menu;							//декларація змінних
	bool exit = true;
	while (exit) {
		cout << "Виберіть завдання (1 або 2) щоб вийти натисніть 3: ";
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
			exit = false;
			break;

		default:
			cout << "Невірний вибір. Спробуйте ще раз." << endl;
			break;
		}
	}
	return 0;
}