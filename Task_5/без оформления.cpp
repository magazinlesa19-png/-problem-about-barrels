#include <iostream>
using namespace std;

int main() {
    const int numBarrels = 240;
    const int numSlaves = 5;
    
    cout << "=== Определение отравленной бочки ===\n\n";
    cout << "Есть " << numBarrels << " бочек и " << numSlaves << " рабов.\n";
    cout << "Каждая бочка получает уникальный троичный код (0=не пить, 1=День1, 2=День2).\n\n";
    
    int barrel;
    cout << "Введите номер бочки с ядом (1-" << numBarrels << "): ";
    cin >> barrel;
    if (barrel < 1 || barrel > numBarrels) {
        cout << "Некорректный номер бочки!\n";
        return 1;
    }

    int digits[numSlaves] = {0};
    int temp = barrel;

    // отравленую >> в троичный код
    for (int i = 0; i < numSlaves; i++) {
        digits[i] = temp % 3;
        temp /= 3;
    }

    cout << "\nПлан для рабов:\n";
    for (int i = 0; i < numSlaves; i++) { // O(numSlaves)
        cout << "Раб " << i+1 << ": ";
        if (digits[i] == 0) cout << "не пить\n";
        else if (digits[i] == 1) cout << "пить в День 1\n";
        else cout << "пить в День 2\n";
    }

    cout << "\n=== Введите результаты эксперимента ===\n";
    bool died1[numSlaves] = {false}, died2[numSlaves] = {false};
    for (int i = 0; i < numSlaves; i++) { // O(numSlaves)
        char resp;
        cout << "Раб " << i+1 << " умер в День 1? (y/n): ";
        cin >> resp;
        died1[i] = (resp == 'y' || resp == 'Y');
        if (!died1[i]) {
            cout << "Раб " << i+1 << " умер в День 2? (y/n): ";
            cin >> resp;
            died2[i] = (resp == 'y' || resp == 'Y');
        }
    }

    // Декодируем номер отравленной бочки
    int poisoned = 0, power = 1;
    for (int i = 0; i < numSlaves; i++) { // O(numSlaves)
        int digit = 0;
        if (died1[i]) digit = 1;
        else if (died2[i]) digit = 2;
        poisoned += digit * power;
        power *= 3;
    }

    cout << "\nРезультаты эксперимента:\n";
    for (int i = 0; i < numSlaves; i++) { // O(numSlaves)
        cout << "Раб " << i+1 << ": ";
        if (died1[i]) cout << "умер в День 1\n";
        else if (died2[i]) cout << "умер в День 2\n";
        else cout << "выжил\n";
    }

    cout << "\nОтравленная бочка: " << poisoned << endl;

    return 0;
}
