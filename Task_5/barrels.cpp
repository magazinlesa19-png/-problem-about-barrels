#include "barrels.hpp"
#include <iostream>
#include <cctype>
#include <string>

using namespace std;

/**
 * Конвертирует номер бочки в троичный код для 5 рабов
 * Сложность: O(numSlaves)
 */
void barrelToTernary(int barrelNum, int* digits) {
    int temp = barrelNum - 1; // Переводим в 0-индексацию
    
    for (int i = 0; i < NUM_SLAVES; i++) {  // O(NUM_SLAVES)
        digits[i] = temp % 3;  // O(1)
        temp /= 3;  // O(1)
    }
}

/**
 * Получает троичную цифру для конкретного раба
 * Сложность: O(1)
 */
int getSlaveAction(int barrelNum, int slaveNum) {
    int temp = barrelNum - 1; // 0-индексация
    
    for (int i = 0; i <= slaveNum; i++) {  // O(slaveNum) но slaveNum <= 4
        if (i == slaveNum) {
            return temp % 3;  // O(1)
        }
        temp /= 3;  // O(1)
    }
    return 0;
}

/**
 * Декодирует номер отравленной бочки из результатов эксперимента
 * Сложность: O(numSlaves)
 */
int decodePoisonedBarrel(bool* diedDay1, bool* diedDay2) {
    int poisoned = 0;  // O(1)
    int power = 1;     // O(1)
    
    for (int i = 0; i < NUM_SLAVES; i++) {  // O(NUM_SLAVES)
        int digit = 0;  // O(1)
        
        if (diedDay1[i]) {
            digit = 1;  // O(1)
        } else if (diedDay2[i]) {
            digit = 2;  // O(1)
        }
        // Иначе digit остается 0
        
        poisoned += digit * power;  // O(1)
        power *= 3;  // O(1)
    }
    
    return poisoned + 1; // Переводим обратно в 1-индексацию
}

/**
 * Печатает план для рабов
 * Сложность: O(numSlaves)
 */
void printSlavePlan(int barrelNum) {
    cout << "\nПлан для рабов (бочка " << barrelNum << "):\n";
    cout << "----------------------------------------\n";
    
    for (int i = 0; i < NUM_SLAVES; i++) {  // O(NUM_SLAVES)
        int action = getSlaveAction(barrelNum, i);  // O(1)
        
        cout << "Раб " << (i + 1) << ": ";
        switch (action) {
            case 0:
                cout << "не пить\n";
                break;
            case 1:
                cout << "пить в День 1\n";
                break;
            case 2:
                cout << "пить в День 2\n";
                break;
        }
    }
    cout << "----------------------------------------\n";
}

/**
 * Проверяет строку на корректность числа
 * Сложность: O(n), где n - длина строки
 */
bool isValidNumber(const string& str) {
    if (str.empty()) return false;  // O(1)
    
    // Проверяем все символы на цифры
    for (char c : str) {  // O(n)
        if (!isdigit(static_cast<unsigned char>(c))) {  // O(1)
            return false;
        }
    }
    
    return true;
}

/**
 * Получает корректный номер бочки от пользователя
 * Сложность: O(n), где n - длина ввода
 */
int getValidBarrelNumber() {
    string input;
    int barrelNumber;
    
    while (true) {
        cout << "\nВведите номер бочки с ядом (1-" << NUM_BARRELS << "): ";
        
        // Читаем всю строку
        getline(cin, input);  // O(n)
        
        // Проверяем, что строка не пустая
        if (input.empty()) {  // O(1)
            cout << "Ошибка! Ввод не может быть пустым.\n";
            continue;
        }
        
        // Проверяем, что строка состоит только из цифр
        if (!isValidNumber(input)) {  // O(n)
            cout << "Ошибка! Введите только цифры (без пробелов и букв).\n";
            continue;
        }
        
        // Пробуем преобразовать в число
        try {
            barrelNumber = stoi(input);  // O(n)
        } catch (...) {
            cout << "Ошибка! Слишком большое число.\n";
            continue;
        }
        
        // Проверяем диапазон
        if (barrelNumber < 1 || barrelNumber > NUM_BARRELS) {  // O(1)
            cout << "Ошибка! Номер бочки должен быть от 1 до " << NUM_BARRELS << ".\n";
            continue;
        }
        
        return barrelNumber;
    }
}

/**
 * Получает ответ Да/Нет от пользователя с проверкой
 * Сложность: O(n), где n - длина ввода
 */
char getYesNoResponse(const string& prompt) {
    string input;
    char response;
    
    while (true) {
        cout << prompt;
        getline(cin, input);  // O(n)
        
        if (input.empty()) {  // O(1)
            cout << "Ошибка! Введите 'y' или 'n'.\n";
            continue;
        }
        
        response = tolower(static_cast<unsigned char>(input[0]));  // O(1)
        
        if (response == 'y' || response == 'n' || 
            response == 'д' || response == 'н') {  // Русские буквы
            return response;
        }
        
        cout << "Ошибка! Введите 'y' (да) или 'n' (нет).\n";
    }
}

/**
 * Получает результаты эксперимента от пользователя с проверками
 * Сложность: O(numSlaves)
 */
void getExperimentResults(bool* diedDay1, bool* diedDay2) {
    cout << "\n=== Введите результаты эксперимента ===\n";
    
    for (int i = 0; i < NUM_SLAVES; i++) {  // O(NUM_SLAVES)
        // Сначала сбрасываем оба массива
        diedDay1[i] = false;
        diedDay2[i] = false;
        
        // День 1
        char day1 = getYesNoResponse("Раб " + to_string(i + 1) + " умер в День 1? (y/n): ");  // O(1)
        
        if (day1 == 'y' || day1 == 'д') {
            diedDay1[i] = true;
            cout << "  → Раб " << (i + 1) << " умер в День 1\n";
            continue; // Если умер в День 1, не спрашиваем про День 2
        }
        
        // День 2 (только если не умер в День 1)
        char day2 = getYesNoResponse("Раб " + to_string(i + 1) + " умер в День 2? (y/n): ");  // O(1)
        
        if (day2 == 'y' || day2 == 'д') {
            diedDay2[i] = true;
            cout << "  → Раб " << (i + 1) << " умер в День 2\n";
        } else {
            cout << "  → Раб " << (i + 1) << " выжил\n";
        }
    }
}

/**
 * Печатает результаты эксперимента
 * Сложность: O(numSlaves)
 */
void printExperimentResults(bool* diedDay1, bool* diedDay2) {
    cout << "\nРезультаты эксперимента:\n";
    cout << "-------------------------\n";
    
    for (int i = 0; i < NUM_SLAVES; i++) {  // O(NUM_SLAVES)
        cout << "Раб " << (i + 1) << ": ";
        
        if (diedDay1[i]) {
            cout << "умер в День 1\n";
        } else if (diedDay2[i]) {
            cout << "умер в День 2\n";
        } else {
            cout << "выжил\n";
        }
    }
    cout << "-------------------------\n";
}

/**
 * Вывод контекстного меню
 * Сложность: O(1)
 */
void printMenu() {
    cout << "========================================\n";
    cout << "    Задача об отравленных бочках\n";
    cout << "========================================\n";
    cout << "Условие:\n";
    cout << "- Есть " << NUM_BARRELS << " бочек вина\n";
    cout << "- Одна бочка отравлена\n";
    cout << "- Яд действует через 1 или 2 дня\n";
    cout << "- У нас есть " << NUM_SLAVES << " рабов для тестирования\n";
    cout << "- Нужно определить отравленную бочку\n";
    cout << "========================================\n";
    cout << "Метод решения: троичная система счисления\n";
    cout << "Каждая бочка = уникальный 5-значный троичный код\n";
    cout << "0 = раб не пьет\n";
    cout << "1 = раб пьет в День 1\n";
    cout << "2 = раб пьет в День 2\n";
    cout << "========================================\n";
}