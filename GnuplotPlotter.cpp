#include "GnuplotPlotter.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector> 

using namespace std;

const string PLOT_DIR = "plots/";
const string DATA_DIR = "data/";

void GnuplotPlotter::executeGnuplot(const string& scriptFilename) const {
    string command = "gnuplot " + PLOT_DIR + scriptFilename;
    system(command.c_str());
    cout << "   -> Згенеровано графік: " << PLOT_DIR << scriptFilename << ".png\n";
}

void GnuplotPlotter::generateDataFile(const string& filename, const map<double, double>& data) const {
    ofstream ofs(DATA_DIR + filename);
    ofs << "# X\tY\n";
    for (const auto& pair : data) {
        ofs << pair.first << "\t" << pair.second << "\n";
    }
    ofs.close();
}

void GnuplotPlotter::generateIntervalData(const string& filename, const vector<IntervalStats>& series, bool isRelative) const {
    ofstream ofs(DATA_DIR + filename);
    ofs << "# X_mid\tFreq\tWidth\n";
    for (const auto& is : series) {
        double freq = isRelative ? is.relativeFrequency : (double)is.frequency;
        double mid = (is.lowerBound + is.upperBound) / 2.0;
        double width = is.upperBound - is.lowerBound;
        ofs << mid << "\t" << freq << "\t" << width << "\n";
    }
    ofs.close();
}

void GnuplotPlotter::plotDiscreteFrequencyPolygon(const map<double, int>& freqMap, const string& suffix) const {
    if (freqMap.empty()) { cout << "Немає дискретних даних для графіку.\n"; return; }

    int minX = static_cast<int>(freqMap.begin()->first);
    int maxX = static_cast<int>(freqMap.rbegin()->first);
    
    vector<pair<double, double>> dataPoints;
    double step = 1.0; 

    dataPoints.push_back({(double)minX - step, 0.0});

    for (int x = minX; x <= maxX; ++x) {
        double frequency = 0.0;

        if (freqMap.count(x)) {
            frequency = (double)freqMap.at(x);
        }
        dataPoints.push_back({(double)x, frequency});
    }

    dataPoints.push_back({(double)maxX + step, 0.0});

    string dataFile = "discrete_freq_" + suffix + ".dat";
    string scriptFile = "discrete_freq_polygon_" + suffix + ".gp";
    string output = "discrete_freq_polygon_" + suffix + ".png";

    ofstream ofs(DATA_DIR + dataFile);
    ofs << "# X\tY\n";
    for (const auto& point : dataPoints) {
        ofs << fixed << setprecision(4) << point.first << "\t" << point.second << "\n";
    }
    ofs.close();

    ofstream gp(PLOT_DIR + scriptFile);
    gp << "set terminal pngcairo enhanced font 'Arial,12'\n";
    gp << "set output '" << PLOT_DIR << output << "'\n";
    gp << "set title 'Полігон ЧАСТОТ (Дискретний ряд)'\n";
    gp << "set xlabel 'Значення (X)'\n";
    gp << "set ylabel 'Частота (N)'\n";
    gp << "set grid\n";
    gp << "set yrange [0:*]\n"; 
    gp << "plot '" << DATA_DIR << dataFile << "' using 1:2 with linespoints title 'N_i', 0\n";
    gp.close();
    
    executeGnuplot(scriptFile);
}

void GnuplotPlotter::plotDiscreteRelativeFrequencyPolygon(const map<double, double>& relFreqMap, const string& suffix) const {
    if (relFreqMap.empty()) { 
        cout << "Немає дискретних даних для графіку.\n"; 
        return; 
    }

    int minX = static_cast<int>(relFreqMap.begin()->first);
    int maxX = static_cast<int>(relFreqMap.rbegin()->first);
    
    vector<pair<double, double>> dataPoints;
    double step = 1.0; 

    dataPoints.push_back({(double)minX - step, 0.0});

    for (int x = minX; x <= maxX; ++x) {
        double frequency = 0.0;
        if (relFreqMap.count(x)) {
            frequency = relFreqMap.at(x);
        }
        dataPoints.push_back({(double)x, frequency});
    }

    dataPoints.push_back({(double)maxX + step, 0.0});

    string dataFile = "discrete_rel_freq_" + suffix + ".dat";
    string scriptFile = "discrete_rel_freq_polygon_" + suffix + ".gp";
    string output = "discrete_rel_freq_polygon_" + suffix + ".png";

    ofstream ofs(DATA_DIR + dataFile);
    ofs << "# X\tY\n";
    for (const auto& point : dataPoints) {
        ofs << fixed << setprecision(4) << point.first << "\t" << point.second << "\n";
    }
    ofs.close();

    ofstream gp(PLOT_DIR + scriptFile);
    gp << "set terminal pngcairo enhanced font 'Arial,12'\n";
    gp << "set output '" << PLOT_DIR << output << "'\n";
    gp << "set title 'Полігон ВІДНОСНИХ частот (Дискретний ряд)'\n";
    gp << "set xlabel 'Значення (X)'\n";
    gp << "set ylabel 'Відносна частота (W)'\n";
    gp << "set grid\n";
    gp << "set yrange [0:*]\n"; 
    gp << "plot '" << DATA_DIR << dataFile << "' using 1:2 with linespoints title 'W_i', 0\n";
    gp.close();
    
    executeGnuplot(scriptFile);
}

void GnuplotPlotter::plotIntervalRelativeFrequencyHistogram(const vector<IntervalStats>& series, const string& suffix) const {
    string dataFile = "interval_rel_freq_" + suffix + ".dat";
    string scriptFile = "interval_rel_freq_hist_" + suffix + ".gp";
    string output = "interval_rel_freq_hist_" + suffix + ".png";

    generateIntervalData(dataFile, series, true); 

    ofstream gp(PLOT_DIR + scriptFile);
    gp << "set terminal pngcairo enhanced font 'Arial,12'\n";
    gp << "set output '" << PLOT_DIR << output << "'\n";
    gp << "set title 'Гістограма ВІДНОСНИХ частот (Інтервальний ряд)'\n";
    gp << "set xlabel 'Значення (X)'\n";
    gp << "set ylabel 'Відносна частота / Ширина інтервалу'\n";
    gp << "set style fill solid 1.0 border -1\n";
    gp << "set style data histograms\n";
    gp << "plot '" << DATA_DIR << dataFile << "' using 1:2:3 with boxes fs solid 0.5 title 'W_i / h_i'\n";
    gp.close();
    executeGnuplot(scriptFile);
}

void GnuplotPlotter::plotIntervalFrequencyHistogram(const vector<IntervalStats>& series, const string& suffix) const {
    string dataFile = "interval_freq_" + suffix + ".dat";
    string scriptFile = "interval_freq_hist_" + suffix + ".gp";
    string output = "interval_freq_hist_" + suffix + ".png";

    generateIntervalData(dataFile, series, false); 

    ofstream gp(PLOT_DIR + scriptFile);
    gp << "set terminal pngcairo enhanced font 'Arial,12'\n";
    gp << "set output '" << PLOT_DIR << output << "'\n";
    gp << "set title 'Гістограма ЧАСТОТ (Інтервальний ряд)'\n";
    gp << "set xlabel 'Значення (X)'\n";
    gp << "set ylabel 'Частота / Ширина інтервалу'\n";
    gp << "set style fill solid 1.0 border -1\n";
    gp << "set style data histograms\n";
    gp << "plot '" << DATA_DIR << dataFile << "' using 1:2:3 with boxes fs solid 0.5 title 'N_i / h_i'\n";
    gp.close();
    executeGnuplot(scriptFile);
}

void GnuplotPlotter::plotIntervalPolygon(const vector<IntervalStats>& series, bool isRelative, const string& suffix) const {
    string type = isRelative ? "rel_freq" : "freq";
    string dataFile = "interval_" + type + "_" + suffix + ".dat";
    string scriptFile = "interval_" + type + "_polygon_" + suffix + ".gp";
    string output = "interval_" + type + "_polygon_" + suffix + ".png";

    ofstream ofs(DATA_DIR + dataFile);
    ofs << "# X\tY\n";

    if (!series.empty()) {
        ofs << series.front().lowerBound << "\t" << 0.0 << "\n";
    }

    for (const auto& is : series) {
        double freq = isRelative ? is.relativeFrequency : (double)is.frequency;
        double mid = (is.lowerBound + is.upperBound) / 2.0;
        ofs << mid << "\t" << freq << "\n";
    }
    
    if (!series.empty()) {
        ofs << series.back().upperBound << "\t" << 0.0 << "\n";
    }
    ofs.close();

    ofstream gp(PLOT_DIR + scriptFile);
    gp << "set terminal pngcairo enhanced font 'Arial,12'\n";
    gp << "set output '" << PLOT_DIR << output << "'\n";
    gp << "set title 'Полігон " << (isRelative ? "ВІДНОСНИХ " : "") << "частот (Інтервальний ряд)'\n";
    gp << "set xlabel 'Середина інтервалу'\n";
    gp << "set ylabel '" << (isRelative ? "Відносна частота (W)" : "Частота (N)") << "'\n";
    gp << "set grid\n";
    gp << "plot '" << DATA_DIR << dataFile << "' using 1:2 with linespoints title 'Полігон'\n";
    gp.close();
    executeGnuplot(scriptFile);
}

void GnuplotPlotter::plotEmpiricalDistributionFunction(const map<double, double>& empiricalMap, const string& suffix) const {
    string dataFile = "empirical_dist_" + suffix + ".dat";
    string scriptFile = "empirical_dist_" + suffix + ".gp";
    string output = "empirical_dist_" + suffix + ".png";

    map<double, double> fullEmpiricalMap = empiricalMap;
    if (!empiricalMap.empty()) {
        fullEmpiricalMap.emplace(empiricalMap.begin()->first - 1.0, 0.0);
    }
    generateDataFile(dataFile, fullEmpiricalMap);

    ofstream gp(PLOT_DIR + scriptFile);
    gp << "set terminal pngcairo enhanced font 'Arial,12'\n";
    gp << "set output '" << PLOT_DIR << output << "'\n";
    gp << "set title 'Емпірична функція розподілу F*(x)'\n";
    gp << "set xlabel 'X'\n";
    gp << "set ylabel 'F*(x)'\n";
    gp << "set yrange [0:1.05]\n";
    gp << "set grid\n";
    gp << "plot '" << DATA_DIR << dataFile << "' using 1:2 with steps title 'F*(x)'\n";
    gp.close();
    executeGnuplot(scriptFile);
}