#ifndef CALCULATION_H
#define CALCULATION_H

#include <vector>
#include <map>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <numeric>
#include <iomanip>


struct IntervalStats {
    double lowerBound;
    double upperBound;
    int frequency;
    double relativeFrequency;
};

class DataCalculator {
    private:
        std::vector<double> data;
        std::map<double, int> discreteFreq;
        std::map<double, double> discreteRelFreq;
        std::vector<IntervalStats> intervalSeries;
        

        void calculateDiscreteFrequencies();
        int calculateOptimalIntervalCount() const;
        void calculateIntervalsAndFrequencies(int k);

    public:
        DataCalculator() = default;
        
        void setData(const std::vector<double>& inputData);
        void loadDataFromConsole(); 
        void sortData();

        void analyzeData(); 
        void printVariationalSeries() const;
        void printDiscreteSeries() const;
        void printIntervalSeries() const;

        std::map<double, double> getEmpiricalDistribution() const;
        void printEmpiricalDistribution() const;

        void printNumericalCharacteristics() const;
        double calculateMean() const;
        double calculateMode() const;
        double calculateMedian() const;
        double calculateVariance() const;
        double calculateCorrectedVariance() const;

        const std::map<double, int>& getDiscreteFreq() const { return discreteFreq; }
        const std::map<double, double>& getDiscreteRelFreq() const { return discreteRelFreq; }
        const std::vector<IntervalStats>& getIntervalSeries() const { return intervalSeries; }

        size_t getDataSize() const { return data.size(); }

        std::vector<double> calculateModes() const;
};

#endif