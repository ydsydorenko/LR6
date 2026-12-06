#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int MAX_N = 50; // Максимальний допустимий розмір масиву за умовою

// Функція для безпечного введення цілого числа в заданому діапазоні [minVal; maxVal]
int input_int_range(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Помилка! Введіть ціле число від " << minVal << " до " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Функція для безпечного введення дійсного числа
double input_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Помилка! Введіть коректне дійсне число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Функція введення розміру та елементів одновимірного масиву
void input_array(double arr[], int& n) {
    n = input_int_range("Введіть розмір масиву N (від 2 до 50): ", 2, MAX_N);
    for (int i = 0; i < n; i++) {
        arr[i] = input_double("Елемент [" + to_string(i + 1) + "]: ");
    }
}

// Функція виведення одновимірного масиву в рядок у порядку зростання індексів
void output_array(const double arr[], int n, const string& title) {
    cout << title << "\n";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

// Функція обробки для Завдання 1 (Array22):
// обчислює суму всіх елементів масиву, крім елементів з номерами від K до L включно
double sum_without_range(const double arr[], int n, int K, int L) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        // Порядковий номер елемента дорівнює (i + 1), виключаємо діапазон [K; L]
        if (i < K - 1 || i > L - 1) {
            sum += arr[i];
        }
    }
    return sum;
}

// Функція перетворення для Завдання 2 (Array102):
// вставляє новий елемент зі значенням 0.0 після елемента з порядковим номером K
void insert_zero_after_k(double arr[], int& n, int K) {
    // Зсуваємо елементи вправо на одну позицію, починаючи з кінця масиву
    for (int i = n; i > K; i--) {
        arr[i] = arr[i - 1];
    }
    arr[K] = 0.0; // Вставляємо 0 після K-го елемента (на індекс K)
    n++;          // Збільшуємо фактичний розмір масиву на 1
}

// Процедура реалізації Завдання 1 (варіант Array22)
void task_array_22() {
    cout << "\n--- Завдання 1 (Array22) ---\n";
    double arr[MAX_N];
    int n = 0;

    input_array(arr, n);
    output_array(arr, n, "Початковий масив:");

    // За умовою Array22: 1 < K <= L <= N (тобто 2 <= K <= n)
    int K = input_int_range("Введіть K (2 <= K <= " + to_string(n) + "): ", 2, n);
    int L = input_int_range("Введіть L (" + to_string(K) + " <= L <= " + to_string(n) + "): ", K, n);

    double result = sum_without_range(arr, n, K, L);
    cout << "Сума елементів, крім номерів з " << K << " по " << L << " включно: " << result << "\n";
}

// Процедура реалізації Завдання 2 (варіант Array102)
void task_array_102() {
    cout << "\n--- Завдання 2 (Array102) ---\n";
    // Виділяємо MAX_N + 1 комірок, щоб вмістити один вставлений нульовий елемент
    double arr[MAX_N + 1];
    int n = 0;

    input_array(arr, n);
    output_array(arr, n, "Заданий масив:");

    // За умовою Array102: 1 <= K <= N
    int K = input_int_range("Введіть K (1 <= K <= " + to_string(n) + "): ", 1, n);

    insert_zero_after_k(arr, n, K);
    output_array(arr, n, "Змінений масив (після вставки 0 після " + to_string(K) + "-го елемента):");
}

// Головна функція програми з меню багаторазового вибору завдань (Завдання 3)
int main() {
    setlocale(LC_ALL, "");

    int menu;
    do {
        cout << "\n================ МЕНЮ ================\n";
        cout << "1 - Завдання 1 (Array22: Сума елементів поза діапазоном [K; L])\n";
        cout << "2 - Завдання 2 (Array102: Вставка 0 після K-го елемента)\n";
        cout << "-1 - Вихід з програми\n";
        cout << "======================================\n";

        menu = input_int_range("Оберіть пункт меню: ", -1, 2);

        switch (menu) {
            case 1:
                task_array_22();
                break;
            case 2:
                task_array_102();
                break;
            case -1:
                cout << "Завершення роботи програми...\n";
                break;
            default:
                cout << "Невірний пункт меню! Спробуйте ще раз.\n";
        }
    } while (menu != -1);

    return 0;
}