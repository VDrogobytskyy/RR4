#include "Calculation.h"
#include "GnuplotPlotter.h"
#include <limits>
#include <iostream>

using namespace std;

const vector<double> variant6_data = {
    155, 166, 175, 135, 168, 194, 164, 205, 174, 148,
    170, 186, 163, 172, 178, 136, 200, 147, 156, 167,
    158, 138, 166, 188, 146, 168, 180, 172, 199, 160,
    174, 162, 184, 172, 190, 186, 140, 163, 150, 170,
    161, 166, 149, 191, 169, 159, 183, 142, 173, 197,
    174, 182, 160, 170, 176, 151, 192, 172, 164, 188,
    170, 158, 193, 152, 169, 180, 156, 177, 144, 166,
    164, 169, 176, 174, 194, 167, 153, 162, 170, 176,
    151, 172, 160, 178, 154, 178, 173, 190, 186, 174,
    167, 145, 180, 169, 184, 189, 163, 172, 150, 170
};

void selectData(DataCalculator& calculator, string& current_suffix) {
    int data_choice = 0;
    cout << "\n-------------------------------------------------------\n";
    cout << "          ВИБІР ДЖЕРЕЛА ДАНИХ\n";
    cout << "-------------------------------------------------------\n";
    cout << "1. Використати вбудовані дані (Варіант 6, 100 значень)\n";
    cout << "2. Ввести власний набір даних з консолі (Ви самі вказуєте кількість)\n";
    cout << "Введіть ваш вибір: ";

    if (!(cin >> data_choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Невірний ввід. Використовуються дані Варіанту 6.\n";
        data_choice = 1;
    }

    if (data_choice == 2) {
       
        calculator.loadDataFromConsole();
        current_suffix = "CustomData";
    } else {
        calculator.setData(variant6_data);
        current_suffix = "Variant6";
    }

    if (calculator.getDataSize() == 0) {
        cout << "\n[ПОМИЛКА] Дані не завантажено або вони порожні. Спробуйте ще раз.\n";
    } else {
        cout << "\n-> УСПІХ! Активний набір даних: " << calculator.getDataSize() << " елементів.\n";
    }
}

void displayMenu(size_t data_size) {
    cout << "\n=======================================================\n";
    cout << "              МЕНЮ СТАТИСТИЧНОГО АНАЛІЗУ\n";
    cout << "=======================================================\n";
    cout << "Поточний набір даних: " << data_size << " елементів.\n";
    cout << "-------------------------------------------------------\n";
    cout << "1. Змінити/Завантажити дані\n";
    cout << "2. Вивести статистичні ряди та варіаційний ряд (Завдання 1)\n";
    cout << "3. Побудувати графіки для Дискретного ряду (Завдання 2)\n";
    cout << "4. Побудувати графіки для Інтервального ряду (Завдання 3)\n";
    cout << "5. Побудувати Емпіричну функцію розподілу F*(x) (Завдання 4)\n";
    cout << "6. Вивести числові характеристики (Завдання 5)\n";
    cout << "0. Вийти з програми\n";
    cout << "-------------------------------------------------------\n";
    cout << "Введіть ваш вибір: ";
}

int main(void){
    DataCalculator calculator;
    GnuplotPlotter plotter;
    string variant_suffix;
    
    selectData(calculator, variant_suffix);
    
    int choice = -1;
    cout << fixed << setprecision(4);

    while (choice != 0) {
        if (calculator.getDataSize() == 0) {
            cout << "\nДані відсутні. Будь ласка, завантажте дані (Вибір 1).\n";
            choice = 1; 
        } else {
            displayMenu(calculator.getDataSize());
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = -1;
                cout << "Невірний ввід, спробуйте ще раз.\n";
                continue;
            }
        }
        
        if (calculator.getDataSize() == 0 && choice != 1 && choice != 0) {
            cout << "\nОперація неможлива. Спочатку завантажте дані.\n";
            continue;
        }
        switch (choice) {
            case 1: 
                selectData(calculator, variant_suffix);
                break;
            case 2:
                calculator.printVariationalSeries();
                calculator.printDiscreteSeries();
                calculator.printIntervalSeries();
                break;
            case 3:
                cout << "\nГенерація графіків для Дискретного ряду:\n";
                plotter.plotDiscreteRelativeFrequencyPolygon(calculator.getDiscreteRelFreq(), variant_suffix);
                plotter.plotDiscreteFrequencyPolygon(calculator.getDiscreteFreq(), variant_suffix);
                break;
            case 4:
                cout << "\nГенерація графіків для Інтервального ряду:\n";
                plotter.plotIntervalRelativeFrequencyHistogram(calculator.getIntervalSeries(), variant_suffix);
                plotter.plotIntervalPolygon(calculator.getIntervalSeries(), true, variant_suffix);
                plotter.plotIntervalFrequencyHistogram(calculator.getIntervalSeries(), variant_suffix);
                plotter.plotIntervalPolygon(calculator.getIntervalSeries(), false, variant_suffix);
                break;
            case 5:
                cout << "\nГенерація графіку для Емпіричної функції розподілу:\n";
                calculator.printEmpiricalDistribution(); 
                plotter.plotEmpiricalDistributionFunction(calculator.getEmpiricalDistribution(), variant_suffix);
                break;
            case 6:
                calculator.printNumericalCharacteristics();
                break;
            case 0:
                cout << "Програма завершена. Результати (графіки) збережені у папці 'plots'.\n";
                break;
            default:
                cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    }
    return 0;
}