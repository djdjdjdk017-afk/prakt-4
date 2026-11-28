#include <iostream>
#include <string>
#include <clocale>
#include <iomanip>

using namespace std;

struct Tariff
{
    int number;// номер тарифа
    double subscriptionFee;// абон. плата
    double includedTraffic;// вкл. объем трафика
    double extraUnitCost;// стоимость доп. ед. трафика
    double usedTraffic;// фактически использованный трафик
};

void printTariff(const Tariff& t)
{
    cout << "Тариф №" << t.number
        << " | Абонентская плата: " << t.subscriptionFee
        << " | Включено: " << t.includedTraffic
        << " | Доп. ед.: " << t.extraUnitCost
        << " | Использовано: " << t.usedTraffic << endl;
}

void printAllTariffs(Tariff tariffs[], int n, const string& message)
{
    cout << "\n=== " << message << " ===" << endl;
    for (int i = 0; i < n; i++)
    {
        printTariff(tariffs[i]);
    }
    cout << endl;
}

double calculateTotalCost(const Tariff& t)
{
    double overLimit = 0;
    if (t.usedTraffic > t.includedTraffic)
    {
        overLimit = t.usedTraffic - t.includedTraffic;
    }
    return t.subscriptionFee + (overLimit * t.extraUnitCost);
}

double calculateUnitCost(const Tariff& t)
{
    if (t.usedTraffic == 0)
    {
        return 0;
    }
    return calculateTotalCost(t) / t.usedTraffic;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << fixed << setprecision(2);

    const int N = 8;
    Tariff tariffs[N];

    cout << "Введите данные для " << N << " тарифов:" << endl;
    for (int i = 0; i < N; i++)
    {
        cout << "\n--- Тариф №" << i + 1 << " ---" << endl;

        cout << "Номер тарифа: ";
        cin >> tariffs[i].number;

        cout << "Абонентская плата: ";
        cin >> tariffs[i].subscriptionFee;

        cout << "Включенный объем трафика: ";
        cin >> tariffs[i].includedTraffic;

        cout << "Стоимость дополнительной единицы трафика: ";
        cin >> tariffs[i].extraUnitCost;

        cout << "Фактически использованный трафик: ";
        cin >> tariffs[i].usedTraffic;
    }

    printAllTariffs(tariffs, N, "Исходные данные");

    cout << "=== Результаты расчетов ===" << endl;
    for (int i = 0; i < N; i++)
    {
        //1. Превышение лимита
        double overLimit = 0;
        if (tariffs[i].usedTraffic > tariffs[i].includedTraffic)
        {
            overLimit = tariffs[i].usedTraffic - tariffs[i].includedTraffic;
        }

        //2. Итоговая стоимость
        double totalCost = calculateTotalCost(tariffs[i]);

        //3. Стоимость одной единицы
        double unitCost = calculateUnitCost(tariffs[i]);

        cout << "Тариф №" << tariffs[i].number
            << " | Превышение: " << overLimit
            << " | Итоговая стоимость: " << totalCost
            << " | Стоимость ед.: " << unitCost << endl;
    }
    cout << endl;

    //4. Тариф с минимальной итоговой стоимостью
    int minTotalIndex = 0;
    for (int i = 1; i < N; i++)
    {
        if (calculateTotalCost(tariffs[i]) < calculateTotalCost(tariffs[minTotalIndex]))
        {
            minTotalIndex = i;
        }
    }
    cout << "Тариф с минимальной ИТОГОВОЙ стоимостью: №"
        << tariffs[minTotalIndex].number
        << " (стоимость: " << calculateTotalCost(tariffs[minTotalIndex]) << ")" << endl;

    //5. Тариф с минимальной стоимостью единицы трафика
    int minUnitIndex = 0;
    for (int i = 1; i < N; i++)
    {
        if (calculateUnitCost(tariffs[i]) < calculateUnitCost(tariffs[minUnitIndex]))
        {
            minUnitIndex = i;
        }
    }
    cout << "Тариф с минимальной стоимостью ЕДИНИЦЫ трафика: №"
        << tariffs[minUnitIndex].number
        << " (стоимость ед.: " << calculateUnitCost(tariffs[minUnitIndex]) << ")" << endl;

    //6. Сортировка по возрастанию итоговой стоимости (пузырьком)
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            if (calculateTotalCost(tariffs[j]) > calculateTotalCost(tariffs[j + 1]))
            {
                Tariff temp = tariffs[j];
                tariffs[j] = tariffs[j + 1];
                tariffs[j + 1] = temp;
            }
        }
    }

    printAllTariffs(tariffs, N, "Тарифы, отсортированные по возрастанию итоговой стоимости");

    return 0;
}