#include "barrels.hpp"
#include <iostream>

using namespace std;

/**
 * Главная функция программы
 * Сложность: O(NUM_SLAVES) = O(5) = O(1)
 */
int main() {
    printMenu();  // O(1) - вывод меню
    
    bool running = true;
    
    while (running) {
        // Получаем корректный номер бочки
        int barrelNumber = getValidBarrelNumber();  // O(n)
        
        // Генерируем и показываем план для рабов
        printSlavePlan(barrelNumber);  // O(NUM_SLAVES)
        
        // Создаем динамические массивы для результатов
        bool* diedDay1 = new bool[NUM_SLAVES];  // O(1)
        bool* diedDay2 = new bool[NUM_SLAVES];  // O(1)
        
        // Получаем результаты эксперимента
        getExperimentResults(diedDay1, diedDay2);  // O(NUM_SLAVES)
        
        // Показываем результаты
        printExperimentResults(diedDay1, diedDay2);  // O(NUM_SLAVES)
        
        // Декодируем номер отравленной бочки
        int poisonedBarrel = decodePoisonedBarrel(diedDay1, diedDay2);  // O(NUM_SLAVES)
        
        cout << "\nОтравленная бочка: " << poisonedBarrel << endl;
        
        // Проверяем правильность
        if (poisonedBarrel == barrelNumber) {
            cout << "✓ Результат совпадает с исходным номером!\n";
        } else {
            cout << "✗ Результат НЕ совпадает с исходным номером!\n";
            cout << "   Исходный номер: " << barrelNumber << endl;
            cout << "   Возможные причины ошибки:\n";
            cout << "   1. Неправильно введены результаты эксперимента\n";
            cout << "   2. Ошибка в алгоритме кодирования/декодирования\n";
        }
        
        // Освобождаем память
        delete[] diedDay1;  // O(1)
        delete[] diedDay2;  // O(1)
        
        // Спрашиваем о продолжении
        char choice = getYesNoResponse("\nХотите проверить другую бочку? (y/n): ");  // O(n)
        
        if (choice == 'n' || choice == 'н') {
            running = false;
        }
    }
    
    cout << "\n========================================\n";
    cout << "    Программа завершена. До свидания!\n";
    cout << "========================================\n";
    
    return 0;
}