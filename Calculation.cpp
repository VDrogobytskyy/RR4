#include "Calculation.h"
#include <limits>
#include <numeric>
#include <cmath>

using namespace std;


void DataCalculator::setData(const std::vector<double>& inputData) {
    data = inputData;
    discreteFreq.clear();
    discreteRelFreq.clear();
    intervalSeries.clear();
    sortData();
    analyzeData();
}

void DataCalculator::loadDataFromConsole() {

    data.clear();
    size_t count;
    cout << "Введіть кількість даних, які ви бажаєте ввести: ";
    if (!(cin >> count) || count == 0) {
        cout << "Невірний ввід кількості. Операція скасована.\n";
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Введіть " << count << " значень (цілі/дробові, розділені пробілами чи Enter):\n";
    data.reserve(count);
    
    for (size_t i = 0; i < count; ++i) {
        double value;
        if (cin >> value) {
            data.push_back(value);
        } else {
            cout << "\nПомилка вводу або недостатньо даних. Завантажено " << data.size() << " значень.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
    
    if (!data.empty()) {
        setData(data); 
    } else {
        cout << "Дані не були завантажені.\n";
    }
}

void DataCalculator::sortData() {
    std::sort(data.begin(), data.end());
}

void DataCalculator::calculateDiscreteFrequencies() {
    discreteFreq.clear();
    discreteRelFreq.clear();
    if (data.empty()) return;

    for (double val : data) {
        discreteFreq[val]++;
    }

    double N = data.size();
    for (const auto& pair : discreteFreq) {
        discreteRelFreq[pair.first] = pair.second / N;
    }
}

int DataCalculator::calculateOptimalIntervalCount() const {
    if (data.size() < 5) return 1;
    return static_cast<int>(round(1 + 3.322 * log10(data.size())));
}

void DataCalculator::calculateIntervalsAndFrequencies(int k) {
    if (data.empty()) return;
    
    double minVal = data.front();
    double maxVal = data.back();
    double range = maxVal - minVal;
    
    double h = range / k;
    
    intervalSeries.clear();
    
    double currentLower = minVal;
    double N = data.size();
    
    for (int i = 0; i < k; ++i) {
        IntervalStats interval;
        interval.lowerBound = currentLower;

        interval.upperBound = (i == k - 1) ? maxVal : currentLower + h;
        interval.frequency = 0;
        
        for (double val : data) {

            if (i < k - 1) {
                if (val >= interval.lowerBound && val < interval.upperBound) {
                    interval.frequency++;
                }
            } 

            else {
                 if (val >= interval.lowerBound && val <= interval.upperBound) {
                    interval.frequency++;
                }
            }
        }

        interval.relativeFrequency = interval.frequency / N;
        intervalSeries.push_back(interval);
        
        currentLower += h;
    }
    
    int totalFreq = 0;
    for (const auto& is : intervalSeries) { totalFreq += is.frequency; }
    
    if (totalFreq != N && N > 0) {

        int diff = N - totalFreq;
        auto maxIt = max_element(intervalSeries.begin(), intervalSeries.end(), 
                                 [](const IntervalStats& a, const IntervalStats& b){ return a.frequency < b.frequency; });
        if (maxIt != intervalSeries.end()) {
            maxIt->frequency += diff;
            maxIt->relativeFrequency = maxIt->frequency / N;
        }
    }
}

void DataCalculator::analyzeData() {
    if (data.empty()) return;
    calculateDiscreteFrequencies();
    int k = calculateOptimalIntervalCount();
    calculateIntervalsAndFrequencies(k);
}

void DataCalculator::printVariationalSeries() const {
    cout << "\n--- 1. Варіаційний ряд ---\n";
    if (data.empty()) { cout << "Дані відсутні.\n"; return; }
    
    cout << "N = " << data.size() << "\n";
    cout << "X_min = " << data.front() << ", X_max = " << data.back() << "\n";
    cout << "Ряд: ";
    for (size_t i = 0; i < data.size(); ++i) {
        cout << fixed << setprecision(4) << data[i] << (i < data.size() - 1 ? "; " : "");
    }
    cout << "\n";
}

void DataCalculator::printDiscreteSeries() const {

    cout << "\n--- Дискретний статистичний ряд ---\n";
    cout << setw(15) << "Значення (x)" << setw(15) << "Частота (n)" << setw(20) << "Відн. частота (w)\n";
    cout << "---------------------------------------------------------\n";
    for (const auto& pair : discreteFreq) {
        double w = discreteRelFreq.at(pair.first);
        cout << setw(15) << fixed << setprecision(4) << pair.first << setw(15) << pair.second << setw(20) << fixed << setprecision(4) << w << "\n";
    }
    cout << "---------------------------------------------------------\n";
    cout << setw(15) << "Сума:" << setw(15) << data.size() << setw(20) << fixed << setprecision(4) << 1.0 << "\n";
}

void DataCalculator::printIntervalSeries() const {

    cout << "\n--- Інтервальний статистичний ряд ---\n";
    cout << "Кількість інтервалів (k): " << calculateOptimalIntervalCount() << "\n";
    cout << setw(25) << "Інтервал" << setw(15) << "Частота (n)" << setw(20) << "Відн. частота (w)\n";
    cout << "---------------------------------------------------------\n";
    for (const auto& is : intervalSeries) {
        cout << setw(8) << "[" << fixed << setprecision(4) << is.lowerBound << "; " 
             << fixed << setprecision(4) << is.upperBound << (is.upperBound == data.back() ? "]" : ")")
             << setw(15) << is.frequency << setw(20) << fixed << setprecision(4) << is.relativeFrequency << "\n";
    }
    cout << "---------------------------------------------------------\n";
    cout << setw(25) << "Сума:" << setw(15) << data.size() << setw(20) << fixed << setprecision(4) << 1.0 << "\n";
}

std::map<double, double> DataCalculator::getEmpiricalDistribution() const {
    std::map<double, double> empiricalMap;
    if (data.empty()) return empiricalMap;

    double cumulativeRelFreq = 0.0;
    
    empiricalMap[data.front() - 0.01] = 0.0; 
    
    for (const auto& pair : discreteRelFreq) {
        cumulativeRelFreq += pair.second;
        empiricalMap[pair.first] = cumulativeRelFreq; 
    }

    empiricalMap[data.back() + 0.01] = 1.0; 
    
    return empiricalMap;
}

void DataCalculator::printEmpiricalDistribution() const {
    cout << "\n--- 4. Емпірична функція розподілу F*(x) ---\n";
    const auto& F_star = getEmpiricalDistribution();
    
    auto it = F_star.begin();
    double prev_x = it->first;
    it++;
    
    cout << "F*(x) = 0.0000, якщо x <= " << fixed << setprecision(2) << data.front() << "\n";

    while (it != F_star.end()) {
        double current_x = it->first;
        double current_F = it->second;
        
        if (current_F > 0.0) {
            cout << "F*(x) = " << fixed << setprecision(4) << current_F 
                 << ", якщо " << fixed << setprecision(2) << prev_x << " < x <= " 
                 << fixed << setprecision(2) << current_x << "\n";
        }
        
        prev_x = current_x;
        it++;
    }
    
    cout << "F*(x) = 1.0000, якщо x > " << fixed << setprecision(2) << data.back() << "\n";
}

double DataCalculator::calculateMean() const {
    if (data.empty()) return 0.0;
    return std::accumulate(data.begin(), data.end(), 0.0) / data.size();
}

std::vector<double> DataCalculator::calculateModes() const {
    std::vector<double> modes;
    if (discreteFreq.empty()) return modes;
    
    auto maxIt = std::max_element(discreteFreq.begin(), discreteFreq.end(), 
                                   [](const auto& a, const auto& b) { return a.second < b.second; });
    
    if (maxIt == discreteFreq.end()) return modes;

    int maxFreq = maxIt->second;

    for (const auto& pair : discreteFreq) {
        if (pair.second == maxFreq) {
            modes.push_back(pair.first);
        }
    }
    
    return modes;
}

double DataCalculator::calculateMode() const {

    auto modes = calculateModes();
    if (!modes.empty()) {
        return modes.front(); 
    }
    return 0.0;
}

double DataCalculator::calculateMedian() const {
    size_t n = data.size();
    if (n == 0) return 0.0;
    
    if (n % 2 != 0) {
        return data[n / 2];
    } else {
        return (data[n / 2 - 1] + data[n / 2]) / 2.0;
    }
}

double DataCalculator::calculateVariance() const {
    if (data.size() < 1) return 0.0;
    double mean = calculateMean();
    double sumOfSquares = 0.0;
    double N = data.size();

    for (double val : data) {
        sumOfSquares += pow(val - mean, 2);
    }
    return sumOfSquares / N;
}

double DataCalculator::calculateCorrectedVariance() const {
    if (data.size() < 2) return 0.0;
    double N = data.size();
    double D_B = calculateVariance();
    return D_B * (N / (N - 1));
}

void DataCalculator::printNumericalCharacteristics() const {
    cout << "\n--- 5. Числові характеристики ---\n";
    if (data.empty()) { cout << "Немає даних для розрахунку.\n"; return; }
    
    double mean = calculateMean();
    auto modes = calculateModes();
    double median = calculateMedian();
    double D_B = calculateVariance();
    double s_2 = calculateCorrectedVariance();
    double sigma_B = sqrt(D_B);
    double s = sqrt(s_2);

    cout << fixed << setprecision(4);

    cout << "Мода (Mo): ............................. ";
    if (modes.size() > 1) {

        for (size_t i = 0; i < modes.size(); ++i) {
            cout << modes[i] << (i < modes.size() - 1 ? "; " : "");
        }
        cout << "\n";
    } else if (modes.size() == 1) {
        cout << modes.front() << "\n";
    } else {
        cout << "N/A" << "\n";
    }
    
    cout << "Медіана (Me): .......................... " << median << "\n";
    cout << "Вибіркове середнє (X_B): ............... " << mean << "\n";
    cout << "Вибіркова дисперсія (D_B): ............. " << D_B << "\n";
    cout << "Виправлена дисперсія (s^2): ............ " << s_2 << "\n";
    cout << "Вибіркове середнє кв. відхил. (σ_B): ... " << sigma_B << "\n";
    cout << "Виправлене середнє кв. відхил. (s): .... " << s << "\n";
}