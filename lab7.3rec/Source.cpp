#include <iostream>
#include <iomanip>

using namespace std;

// --- 1. Рекурсивне введення та виведення ---

void InputMatrixRecursive(int** a, int k, int n, int i, int j) {
    cout << "a[" << i << "][" << j << "] = ";
    cin >> a[i][j];
    if (j < n - 1)
        InputMatrixRecursive(a, k, n, i, j + 1);
    else if (i < k - 1)
        InputMatrixRecursive(a, k, n, i + 1, 0);
}

void PrintMatrixRecursive(int** a, int k, int n, int i, int j) {
    cout << setw(5) << a[i][j];
    if (j < n - 1)
        PrintMatrixRecursive(a, k, n, i, j + 1);
    else {
        cout << endl;
        if (i < k - 1)
            PrintMatrixRecursive(a, k, n, i + 1, 0);
    }
}

// --- 2. Добуток у рядках без від'ємних елементів (int-функція) ---

// Перевіряє, чи є в рядку від'ємні елементи
bool HasNegativeInRow(int** a, int row, int n, int j) {
    if (j >= n) return false;
    if (a[row][j] < 0) return true;
    return HasNegativeInRow(a, row, n, j + 1);
}

// Обчислює добуток одного конкретного рядка
int GetRowProduct(int** a, int row, int n, int j) {
    if (j >= n) return 1;
    return a[row][j] * GetRowProduct(a, row, n, j + 1);
}

// Основна рекурсія для завдання 1
int ProductOfPositiveRows(int** a, int k, int n, int i, bool& foundAny) {
    if (i >= k) return 1;

    int currentProduct = 1;
    if (!HasNegativeInRow(a, i, n, 0)) {
        foundAny = true;
        currentProduct = GetRowProduct(a, i, n, 0);
    }

    return currentProduct * ProductOfPositiveRows(a, k, n, i + 1, foundAny);
}

// --- 3. Максимум сум паралельних діагоналей (void-функція) ---

// Обчислює суму однієї діагоналі, що починається з (r, c)
int SumDiagonal(int** a, int r, int c, int k, int n) {
    if (r >= k || c >= n) return 0;
    return a[r][c] + SumDiagonal(a, r + 1, c + 1, k, n);
}

// Рекурсивно перебирає всі паралельні діагоналі
void FindMaxDiagonalSumRecursive(int** a, int k, int n, int d, bool isUpper, int& maxSum, bool& isFirst) {
    // Базові умови виходу для верхніх (по стовпцях) та нижніх (по рядках) діагоналей
    if (isUpper && d >= n) return;
    if (!isUpper && d >= k) return;

    int currentSum = isUpper ? SumDiagonal(a, 0, d, k, n) : SumDiagonal(a, d, 0, k, n);

    if (isFirst || currentSum > maxSum) {
        maxSum = currentSum;
        isFirst = false;
    }

    FindMaxDiagonalSumRecursive(a, k, n, d + 1, isUpper, maxSum, isFirst);
}

// --- 4. Рекурсивне видалення пам'яті ---

void DeleteMatrixRecursive(int** a, int k, int i) {
    if (i >= k) return;
    delete[] a[i];
    DeleteMatrixRecursive(a, k, i + 1);
}

int main() {
    int k, n;
    setlocale(LC_ALL, "ukr");
    cout << "k = "; cin >> k;
    cout << "n = "; cin >> n;

    // Динамічне виділення
    int** a = new int* [k];
    for (int i = 0; i < k; i++) a[i] = new int[n];

    cout << "Введіть елементи:" << endl;
    InputMatrixRecursive(a, k, n, 0, 0);

    cout << "\nМатриця:" << endl;
    PrintMatrixRecursive(a, k, n, 0, 0);

    // Виконання завдання 1
    bool foundAny = false;
    int product = ProductOfPositiveRows(a, k, n, 0, foundAny);

    // Виконання завдання 2
    int maxDiagSum = 0;
    bool isFirst = true;
    FindMaxDiagonalSumRecursive(a, k, n, 1, true, maxDiagSum, isFirst);  // Вище головної
    FindMaxDiagonalSumRecursive(a, k, n, 1, false, maxDiagSum, isFirst); // Нижче головної

    // Виведення результатів
    cout << "\n--- Результати ---" << endl;
    if (foundAny) cout << "1. Добуток: " << product << endl;
    else cout << "1. Рядків без від'ємного немає." << endl;

    cout << "2. Максимальна сума діагоналей: " << maxDiagSum << endl;

    // Очищення
    DeleteMatrixRecursive(a, k, 0);
    delete[] a;

    return 0;
}