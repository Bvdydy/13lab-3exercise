//============================================================================
// ЛАБОРАТОРНАЯ РАБОТА №13. БОНУСНЫЕ ЗАДАНИЯ А, Б, В
// Решение систем линейных уравнений с применением к геометрическим задачам
//============================================================================

#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdlib>

using namespace std;

//============================================================================
// ЧАСТЬ 1: ЯДРО - МЕТОД ГАУССА-ЖОРДАНА (ПОВТОРНОЕ ИСПОЛЬЗОВАНИЕ)
//============================================================================

// Вывод матрицы в файл
void PrintMatrix(ofstream& out, double** matrix, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            out << fixed << setprecision(3) << matrix[i][j] << "\t";
        }
        out << endl;
    }
}

// Создание динамической матрицы
double** CreateMatrix(int m, int n) {
    double** matrix = new double* [m];
    for (int i = 0; i < m; i++) {
        matrix[i] = new double[n];
    }
    return matrix;
}

// Удаление динамической матрицы
void DeleteMatrix(double** matrix, int m) {
    for (int i = 0; i < m; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

// Метод Гаусса-Жордана (возвращает: 1-единственное, 0-нет, -1-много)
int GaussJordan(double** matrix, int m, int n, double epsilon = 1e-9) {
    int lead = 0;

    for (int row = 0; row < m && lead < n; row++) {
        // ЭЛЕМЕНТАРНОЕ ПРЕОБРАЗОВАНИЕ 1: Выбор главного элемента
        int sel = row;
        for (int i = row + 1; i < m; i++) {
            if (fabs(matrix[i][lead]) > fabs(matrix[sel][lead]))
                sel = i;
        }

        if (fabs(matrix[sel][lead]) < epsilon) {
            lead++;
            row--;
            continue;
        }

        // ЭЛЕМЕНТАРНОЕ ПРЕОБРАЗОВАНИЕ 2: Перестановка строк
        if (sel != row) {
            for (int j = 0; j < n + 1; j++) {
                double temp = matrix[row][j];
                matrix[row][j] = matrix[sel][j];
                matrix[sel][j] = temp;
            }
        }

        // ЭЛЕМЕНТАРНОЕ ПРЕОБРАЗОВАНИЕ 3: Умножение строки на число
        double div = matrix[row][lead];
        for (int j = 0; j < n + 1; j++) {
            matrix[row][j] /= div;
        }

        // ЭЛЕМЕНТАРНОЕ ПРЕОБРАЗОВАНИЕ 4: Прибавление строки к другой
        for (int i = 0; i < m; i++) {
            if (i != row) {
                double sub = matrix[i][lead];
                for (int j = 0; j < n + 1; j++) {
                    matrix[i][j] -= sub * matrix[row][j];
                }
            }
        }
        lead++;
    }

    // Проверка на несовместность
    for (int i = 0; i < m; i++) {
        bool allZero = true;
        for (int j = 0; j < n; j++) {
            if (fabs(matrix[i][j]) > epsilon) {
                allZero = false;
                break;
            }
        }
        if (allZero && fabs(matrix[i][n]) > epsilon) {
            return 0;
        }
    }

    // Подсчет ранга
    int rank = 0;
    for (int i = 0; i < m; i++) {
        bool zeroRow = true;
        for (int j = 0; j < n; j++) {
            if (fabs(matrix[i][j]) > epsilon) {
                zeroRow = false;
                break;
            }
        }
        if (!zeroRow) rank++;
    }

    if (rank < n) return -1;
    return 1;
}

//============================================================================
// ЧАСТЬ 2: ЗАДАЧА А - ПЕРЕСЕЧЕНИЕ ДВУХ ПРЯМЫХ НА ПЛОСКОСТИ
//============================================================================

void Task_A(ofstream& out) {
    out << "\n========================================================" << endl;
    out << "ЗАДАЧА А: Пересечение двух прямых на плоскости" << endl;
    out << "========================================================\n" << endl;

    // Уравнения прямых: A1*x + B1*y = C1, A2*x + B2*y = C2
    double A1, B1, C1, A2, B2, C2;

    out << "Введите коэффициенты первой прямой (A1*x + B1*y = C1):" << endl;
    out << "Пример: 2*x + 3*y = 6" << endl;
    cout << "Задача А - Прямая 1 (A1 B1 C1): ";
    cin >> A1 >> B1 >> C1;

    cout << "Задача А - Прямая 2 (A2 B2 C2): ";
    cin >> A2 >> B2 >> C2;

    out << "Прямая 1: " << A1 << "*x + " << B1 << "*y = " << C1 << endl;
    out << "Прямая 2: " << A2 << "*x + " << B2 << "*y = " << C2 << endl << endl;

    // Создаём матрицу 2x3 (2 уравнения, 2 неизвестных + свободный член)
    double** matrix = CreateMatrix(2, 3);
    matrix[0][0] = A1; matrix[0][1] = B1; matrix[0][2] = C1;
    matrix[1][0] = A2; matrix[1][1] = B2; matrix[1][2] = C2;

    out << "Расширенная матрица системы:" << endl;
    PrintMatrix(out, matrix, 2, 3);
    out << endl;

    int result = GaussJordan(matrix, 2, 2);

    out << "Матрица после приведения:" << endl;
    PrintMatrix(out, matrix, 2, 3);
    out << endl;

    if (result == 1) {
        double x = 0, y = 0;
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < 2; i++) {
                if (fabs(matrix[i][j] - 1.0) < 1e-5) {
                    if (j == 0) x = matrix[i][2];
                    if (j == 1) y = matrix[i][2];
                }
            }
        }
        out << "✅ РЕШЕНИЕ: Прямые пересекаются в точке:" << endl;
        out << "   X = " << fixed << setprecision(4) << x << endl;
        out << "   Y = " << fixed << setprecision(4) << y << endl;
        out << "\nКоординаты точки пересечения: P(" << x << "; " << y << ")" << endl;

        // Сохраняем для визуализации
        ofstream vizData("viz_taskA.txt");
        vizData << A1 << " " << B1 << " " << C1 << endl;
        vizData << A2 << " " << B2 << " " << C2 << endl;
        vizData << x << " " << y << endl;
        vizData.close();

    }
    else if (result == 0) {
        out << "❌ Прямые параллельны и не пересекаются (нет решений)" << endl;
    }
    else {
        out << "⚠️ Прямые совпадают (бесконечно много точек пересечения)" << endl;
    }

    DeleteMatrix(matrix, 2);
}

//============================================================================
// ЧАСТЬ 3: ЗАДАЧА Б - ПЕРЕСЕЧЕНИЕ ТРЁХ ПЛОСКОСТЕЙ В 3D
//============================================================================

void Task_B(ofstream& out) {
    out << "\n========================================================" << endl;
    out << "ЗАДАЧА Б: Пересечение трёх плоскостей в 3D пространстве" << endl;
    out << "========================================================\n" << endl;

    // Уравнения плоскостей: A*x + B*y + C*z = D
    double coeffs[3][4];

    for (int i = 0; i < 3; i++) {
        out << "Введите коэффициенты плоскости " << (i + 1) << " (A*x + B*y + C*z = D):" << endl;
        cout << "Задача Б - Плоскость " << (i + 1) << " (A B C D): ";
        cin >> coeffs[i][0] >> coeffs[i][1] >> coeffs[i][2] >> coeffs[i][3];
        out << "Плоскость " << (i + 1) << ": " << coeffs[i][0] << "*x + "
            << coeffs[i][1] << "*y + " << coeffs[i][2] << "*z = " << coeffs[i][3] << endl;
    }
    out << endl;

    // Создаём матрицу 3x4
    double** matrix = CreateMatrix(3, 4);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            matrix[i][j] = coeffs[i][j];
        }
    }

    out << "Расширенная матрица системы:" << endl;
    PrintMatrix(out, matrix, 3, 4);
    out << endl;

    int result = GaussJordan(matrix, 3, 3);

    out << "Матрица после приведения:" << endl;
    PrintMatrix(out, matrix, 3, 4);
    out << endl;

    if (result == 1) {
        double x = 0, y = 0, z = 0;
        for (int j = 0; j < 3; j++) {
            for (int i = 0; i < 3; i++) {
                if (fabs(matrix[i][j] - 1.0) < 1e-5) {
                    if (j == 0) x = matrix[i][3];
                    if (j == 1) y = matrix[i][3];
                    if (j == 2) z = matrix[i][3];
                }
            }
        }
        out << "✅ РЕШЕНИЕ: Плоскости пересекаются в точке:" << endl;
        out << "   X = " << fixed << setprecision(4) << x << endl;
        out << "   Y = " << fixed << setprecision(4) << y << endl;
        out << "   Z = " << fixed << setprecision(4) << z << endl;
        out << "\nКоординаты точки пересечения: P(" << x << "; " << y << "; " << z << ")" << endl;

        // Сохраняем для визуализации
        ofstream vizData("viz_taskB.txt");
        for (int i = 0; i < 3; i++) {
            vizData << coeffs[i][0] << " " << coeffs[i][1] << " "
                << coeffs[i][2] << " " << coeffs[i][3] << endl;
        }
        vizData << x << " " << y << " " << z << endl;
        vizData.close();

    }
    else if (result == 0) {
        out << "❌ Плоскости не имеют общей точки пересечения (нет решений)" << endl;
    }
    else {
        out << "⚠️ Плоскости пересекаются по прямой или совпадают (много решений)" << endl;
    }

    DeleteMatrix(matrix, 3);
}

//============================================================================
// ЧАСТЬ 4: ЗАДАЧА В - ПЛОЩАДЬ ТРЕУГОЛЬНИКА ИЗ ТРЁХ ПРЯМЫХ
//============================================================================

// Структура для хранения точки
struct Point {
    double x, y;
    bool exists;
};

// Поиск пересечения двух прямых
Point FindIntersection(double A1, double B1, double C1,
    double A2, double B2, double C2) {
    Point p = { 0, 0, false };

    double** matrix = CreateMatrix(2, 3);
    matrix[0][0] = A1; matrix[0][1] = B1; matrix[0][2] = C1;
    matrix[1][0] = A2; matrix[1][1] = B2; matrix[1][2] = C2;

    int result = GaussJordan(matrix, 2, 2);

    if (result == 1) {
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < 2; i++) {
                if (fabs(matrix[i][j] - 1.0) < 1e-5) {
                    if (j == 0) p.x = matrix[i][2];
                    if (j == 1) p.y = matrix[i][2];
                }
            }
        }
        p.exists = true;
    }

    DeleteMatrix(matrix, 2);
    return p;
}

// Вычисление площади треугольника по координатам вершин
double TriangleArea(Point p1, Point p2, Point p3) {
    // Формула: S = 0.5 * |x1(y2-y3) + x2(y3-y1) + x3(y1-y2)|
    double area = 0.5 * fabs(
        p1.x * (p2.y - p3.y) +
        p2.x * (p3.y - p1.y) +
        p3.x * (p1.y - p2.y)
    );
    return area;
}

void Task_V(ofstream& out) {
    out << "\n========================================================" << endl;
    out << "ЗАДАЧА В: Площадь треугольника из трёх прямых" << endl;
    out << "========================================================\n" << endl;

    // Три прямые: A*x + B*y = C
    double lines[3][3];

    for (int i = 0; i < 3; i++) {
        out << "Введите коэффициенты прямой " << (i + 1) << " (A*x + B*y = C):" << endl;
        cout << "Задача В - Прямая " << (i + 1) << " (A B C): ";
        cin >> lines[i][0] >> lines[i][1] >> lines[i][2];
        out << "Прямая " << (i + 1) << ": " << lines[i][0] << "*x + "
            << lines[i][1] << "*y = " << lines[i][2] << endl;
    }
    out << endl;

    // Находим 3 точки пересечения (каждая пара прямых)
    Point P1 = FindIntersection(lines[0][0], lines[0][1], lines[0][2],
        lines[1][0], lines[1][1], lines[1][2]);
    Point P2 = FindIntersection(lines[1][0], lines[1][1], lines[1][2],
        lines[2][0], lines[2][1], lines[2][2]);
    Point P3 = FindIntersection(lines[2][0], lines[2][1], lines[2][2],
        lines[0][0], lines[0][1], lines[0][2]);

    out << "ТОЧКИ ПЕРЕСЕЧЕНИЯ ПРЯМЫХ:" << endl;
    out << "--------------------------------------------------------" << endl;

    if (P1.exists) {
        out << "P1 (прямые 1 и 2): (" << fixed << setprecision(4)
            << P1.x << "; " << P1.y << ")" << endl;
    }
    else {
        out << "P1: Прямые 1 и 2 параллельны (нет пересечения)" << endl;
    }

    if (P2.exists) {
        out << "P2 (прямые 2 и 3): (" << fixed << setprecision(4)
            << P2.x << "; " << P2.y << ")" << endl;
    }
    else {
        out << "P2: Прямые 2 и 3 параллельны (нет пересечения)" << endl;
    }

    if (P3.exists) {
        out << "P3 (прямые 3 и 1): (" << fixed << setprecision(4)
            << P3.x << "; " << P3.y << ")" << endl;
    }
    else {
        out << "P3: Прямые 3 и 1 параллельны (нет пересечения)" << endl;
    }

    out << "--------------------------------------------------------" << endl;

    // Вычисляем площадь
    if (P1.exists && P2.exists && P3.exists) {
        double area = TriangleArea(P1, P2, P3);
        out << "\n✅ ПЛОЩАДЬ ТРЕУГОЛЬНИКА:" << endl;
        out << "   S = " << fixed << setprecision(4) << area << " кв.ед." << endl;

        // Проверка на вырожденность (точки на одной прямой)
        if (area < 1e-6) {
            out << "\n⚠️ ВНИМАНИЕ: Треугольник вырожденный (точки на одной прямой)" << endl;
        }

        // Сохраняем для визуализации
        ofstream vizData("viz_taskV.txt");
        for (int i = 0; i < 3; i++) {
            vizData << lines[i][0] << " " << lines[i][1] << " " << lines[i][2] << endl;
        }
        vizData << P1.x << " " << P1.y << endl;
        vizData << P2.x << " " << P2.y << endl;
        vizData << P3.x << " " << P3.y << endl;
        vizData << area << endl;
        vizData.close();

    }
    else {
        out << "\n❌ Невозможно построить треугольник (не все прямые пересекаются)" << endl;
    }
}

//============================================================================
// ЧАСТЬ 5: ВИЗУАЛИЗАЦИЯ (БОНУС)
//============================================================================

void GenerateVisualization(int taskNum) {
    string vizProgram = "visualizer.exe";

    // Проверяем существование файла визуализатора
    ifstream test(vizProgram);
    if (test.good()) {
        cout << "\n📊 Запуск программы визуализации..." << endl;
        string cmd = "system(\"" + vizProgram + "\")";
        system(vizProgram.c_str());
    }
    else {
        cout << "\n📊 Файл visualizer.exe не найден." << endl;
        cout << "   Для визуализации создайте программу рисования графиков" << endl;
        cout << "   и поместите visualizer.exe в одну папку с этой программой." << endl;
        cout << "   Данные для визуализации сохранены в файлах viz_task*.txt" << endl;
    }
}

//============================================================================
// ЧАСТЬ 6: ГЛАВНАЯ ФУНКЦИЯ (МЕНЮ)
//============================================================================

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "========================================================" << endl;
    cout << "   ЛАБОРАТОРНАЯ РАБОТА №13. БОНУСНЫЕ ЗАДАНИЯ А, Б, В" << endl;
    cout << "   Решение систем линейных уравнений" << endl;
    cout << "========================================================" << endl << endl;

    ofstream outFile("output_bonus.txt");
    outFile << "========================================================" << endl;
    outFile << "   ЛАБОРАТОРНАЯ РАБОТА №13. БОНУСНЫЕ ЗАДАНИЯ" << endl;
    outFile << "   Отчёт о выполнении" << endl;
    outFile << "========================================================" << endl;
    outFile << "Дата выполнения: " << __DATE__ << " " << __TIME__ << endl << endl;

    int choice;
    do {
        cout << "\nВыберите задачу для решения:" << endl;
        cout << "  1 - Задача А (Пересечение двух прямых)" << endl;
        cout << "  2 - Задача Б (Пересечение трёх плоскостей в 3D)" << endl;
        cout << "  3 - Задача В (Площадь треугольника из трёх прямых)" << endl;
        cout << "  4 - Решить ВСЕ задачи (А + Б + В)" << endl;
        cout << "  0 - Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        outFile << "\n===============================================" << endl;
        outFile << "ВЫБОР ПОЛЬЗОВАТЕЛЯ: " << choice << endl;
        outFile << "===============================================" << endl;

        switch (choice) {
        case 1:
            Task_A(outFile);
            GenerateVisualization(1);
            break;
        case 2:
            Task_B(outFile);
            GenerateVisualization(2);
            break;
        case 3:
            Task_V(outFile);
            GenerateVisualization(3);
            break;
        case 4:
            Task_A(outFile);
            Task_B(outFile);
            Task_V(outFile);
            GenerateVisualization(4);
            break;
        case 0:
            cout << "Завершение работы программы..." << endl;
            break;
        default:
            cout << "Неверный выбор! Попробуйте снова." << endl;
        }

    } while (choice != 0);

    outFile << "\n========================================================" << endl;
    outFile << "Работа завершена" << endl;
    outFile << "========================================================" << endl;
    outFile.close();

    cout << "\n✅ Результаты сохранены в файл: output_bonus.txt" << endl;
    cout << "✅ Данные для визуализации: viz_taskA.txt, viz_taskB.txt, viz_taskV.txt" << endl;

    return 0;
}