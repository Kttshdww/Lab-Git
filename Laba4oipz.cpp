#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cmath>
#include <windows.h>

using namespace std;

void checkValidInput()
{
    if (cin.fail())
    {
        cin.clear();
        cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        throw "Incorrect input";
    }
}

void checkValidParams(double a, double b, double step, int n)
{
    if (a > b || step <= 0 || n < 0)
    {
        throw "Input correct data";
    }
}

double calculate(int n, double x)
{
    double y = 0;

    if (x <= 0)
    {
        int i = 2;
        while (i <= n - 1)
        {
            y = y + x / i;
            i = i + 1;
        }
    }
    else
    {
        int i = 0;
        while (i <= n - 1)
        {
            int j = 0;
            while (j <= i)
            {
                y = y + (double)i / (j + x);
                j = j + 1;
            }
            i = i + 1;
        }
    }

    return y;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int n;
    double a, b, step;
    char saveToFile;
    char repeatChoice;

    do
    {
        try
        {
            cout << "Введіть початок a, кінець b, крок h та n (через пробіл): \n";
            cin >> a >> b >> step >> n;
            checkValidInput();
            checkValidParams(a, b, step, n);

            cout << "Чи бажаєте зберегти результати у файл? (y/n): ";
            cin >> saveToFile;
            checkValidInput();

            ofstream fout;
            string fileName;
            bool isFileEnabled = (saveToFile == 'y' || saveToFile == 'Y');

            if (isFileEnabled)
            {
                cout << "Введіть ім'я файлу (наприклад, report.txt): ";
                cin >> fileName;
                fout.open(fileName);
                if (!fout.is_open())
                {
                    throw "Помилка при відкритті файлу!";
                }
                fout << "Параметри розрахунку: a = " << a << ", b = " << b << ", h = " << step << ", n = " << n << endl;
                fout << "=========================================" << endl;
            }

            int steps = static_cast<int>(floor((b - a) / step + 1e-9));

            double minY = 0.0;
            double maxY = 0.0;
            double sumY = 0.0;
            int count = 0;

            for (int k = 0; k <= steps; ++k)
            {
                double x = a + k * step;
                if (fabs(x) < 1e-12)
                {
                    x = 0.0;
                }

                double y = calculate(n, x);

                if (count == 0)
                {
                    minY = y;
                    maxY = y;
                }
                else
                {
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                }
                sumY += y;
                count++;

                cout << "x = " << x << "; y = " << y << endl;

                if (isFileEnabled)
                {
                    fout << "x: " << x << " | y: " << y << endl;
                }
            }

            double avgY = (count > 0) ? (sumY / count) : 0.0;
            cout << "-----------------" << endl;
            cout << "Статистика: min(y) = " << minY << "; max(y) = " << maxY << "; avg(y) = " << avgY << endl;

            if (isFileEnabled)
            {
                fout << "=========================================" << endl;
                fout << "Кількість точок: " << count << endl;
                fout << "Мінімальне y: " << minY << endl;
                fout << "Максимальне y: " << maxY << endl;
                fout << "Середнє y: " << avgY << endl;
                fout.close();
                cout << "Результати успішно збережено у файл " << fileName << endl;
            }
        }
        catch (const char* ex)
        {
            cout << "Помилка: " << ex << endl;
        }
        catch (...)
        {
            cout << "Unknown error" << endl;
        }

        cout << "\nБажаєте виконати новий розрахунок? (y/n): ";
        cin >> repeatChoice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            repeatChoice = 'n';
        }
        cout << endl;

    } while (repeatChoice == 'y' || repeatChoice == 'Y');

    return 0;
}