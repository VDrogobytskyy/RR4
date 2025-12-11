#ifndef GNUPLOT_PLOTTER_H
#define GNUPLOT_PLOTTER_H

#include "Calculation.h"
#include <string>

class GnuplotPlotter {
    private:
        void generateDataFile(const std::string& filename, const std::map<double, double>& data) const;
        void generateIntervalData(const std::string& filename, const std::vector<IntervalStats>& series, bool isRelative) const;
        void executeGnuplot(const std::string& scriptFilename) const;

    public:
        GnuplotPlotter() = default;

        void plotDiscreteFrequencyPolygon(const std::map<double, int>& freqMap, const std::string& suffix) const;
        void plotDiscreteRelativeFrequencyPolygon(const std::map<double, double>& relFreqMap, const std::string& suffix) const;
        void plotIntervalFrequencyHistogram(const std::vector<IntervalStats>& series, const std::string& suffix) const;
        void plotIntervalRelativeFrequencyHistogram(const std::vector<IntervalStats>& series, const std::string& suffix) const;
        void plotIntervalPolygon(const std::vector<IntervalStats>& series, bool isRelative, const std::string& suffix) const;
        void plotEmpiricalDistributionFunction(const std::map<double, double>& empiricalMap, const std::string& suffix) const;
};

#endif