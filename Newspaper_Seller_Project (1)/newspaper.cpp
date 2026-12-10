// Newspaper Seller Problem - Monte Carlo + exact analytical solution
// Build: g++ -std=c++17 -O2 newspaper.cpp -o newspaper
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;

// ---------- Model data (edit here) ----------
const double P = 0.60, C = 0.30, S = 0.05;          // price, cost, scrap ($)
const vector<int>    DEMAND = {40,50,60,70,80,90,100};
const vector<string> TYPE   = {"Good","Fair","Poor"};
const vector<double> TYPE_P = {0.35,0.45,0.20};
const vector<vector<double>> PMF = {                 // ASSUMED demand pmf
    {0.03,0.05,0.15,0.20,0.35,0.15,0.07},            // Good
    {0.10,0.18,0.40,0.20,0.08,0.04,0.00},            // Fair
    {0.44,0.22,0.16,0.12,0.06,0.00,0.00}};           // Poor
const int DAYS = 20, REPS = 10000;

int pick(const vector<double>& pmf, double r) {      // inverse transform
    double c = 0;
    for (size_t i = 0; i < pmf.size(); ++i) { c += pmf[i]; if (r < c - 1e-12) return (int)i; }
    return (int)pmf.size() - 1;
}
double profit(int x, int d) { return P*min(x,d) + S*max(x-d,0) - C*x; }

double expected(int x) {                             // exact E[Z(x,d)]
    double e = 0;
    for (size_t t = 0; t < TYPE.size(); ++t)
        for (size_t i = 0; i < DEMAND.size(); ++i)
            e += TYPE_P[t]*PMF[t][i]*profit(x, DEMAND[i]);
    return e;
}

struct Result { int x; double exact, mean, sd, lo, hi, pOut, unsold; };

double expectedType(int x, size_t t) {               // E[Z] when day type is known
    double e = 0;
    for (size_t i = 0; i < DEMAND.size(); ++i) e += PMF[t][i]*profit(x, DEMAND[i]);
    return e;
}

int main() {
#ifdef _WIN32
    system("");   // enable ANSI colours in the Windows console
#endif
    const string G="\033[32m", Y="\033[33m", B="\033[36m", W="\033[1m", N="\033[0m";
    mt19937 gen(2026);
    uniform_real_distribution<double> U(0.0, 1.0);

    // Common random numbers: every X is tested on the same demands
    vector<int> demand((size_t)DAYS*REPS);
    for (int& d : demand) { int t = pick(TYPE_P, U(gen)); d = DEMAND[pick(PMF[t], U(gen))]; }

    vector<Result> res;
    for (int x : DEMAND) {
        double sum = 0, sq = 0; long long out = 0; double left_ = 0;
        for (int r = 0; r < REPS; ++r) {
            double total = 0;
            for (int k = 0; k < DAYS; ++k) {
                int d = demand[(size_t)r*DAYS+k];
                total += profit(x, d); if (d > x) ++out; left_ += max(x-d, 0);
            }
            double avg = total / DAYS;
            sum += avg; sq += avg*avg;
        }
        double m = sum/REPS, sd = sqrt((sq - REPS*m*m)/(REPS-1)), h = 1.96*sd/sqrt((double)REPS);
        res.push_back({x, expected(x), m, sd, m-h, m+h, 100.0*out/demand.size(), left_/demand.size()});
    }
    auto best = *max_element(res.begin(), res.end(),
                 [](const Result& a, const Result& b){ return a.mean < b.mean; });

    cout << B << W << "\n  ==============================================================\n"
         << "        NEWSPAPER SELLER  |  MONTE CARLO DECISION SYSTEM\n"
         << "  ==============================================================\n" << N;
    cout << "  P=$" << fixed << setprecision(2) << P << "  C=$" << C << "  S=$" << S
         << "  |  " << REPS << " replications x " << DAYS << " days\n\n";

    cout << W << "  Demand CDF\n  d      Good    Fair    Poor\n" << N;
    double c[3] = {0,0,0};
    for (size_t i = 0; i < DEMAND.size(); ++i) {
        cout << "  " << left << setw(5) << DEMAND[i] << right;
        for (int t = 0; t < 3; ++t) { c[t] += PMF[t][i]; cout << setw(6) << c[t] << "  "; }
        cout << '\n';
    }

    // Sample trace of the first 20 days (fresh stream, best X)
    mt19937 g2(7);
    cout << W << "\n  Sample run (X = " << best.x << ")\n"
         << "  Day  R1     Type  R2     Demand  Profit($)\n" << N;
    double total = 0;
    for (int day = 1; day <= DAYS; ++day) {
        double r1 = U(g2), r2 = U(g2); int t = pick(TYPE_P, r1), d = DEMAND[pick(PMF[t], r2)];
        double z = profit(best.x, d); total += z;
        cout << "  " << setw(3) << day << "  " << setprecision(3) << r1 << "  " << TYPE[t]
             << "  " << r2 << "  " << setw(6) << d << "  " << setprecision(2) << setw(8) << z << '\n';
    }
    cout << "  Total = $" << total << "   Average/day = $" << total/DAYS << "\n";

    cout << W << "\n  X     Exact E[Z]  Sim mean  StdDev       95% CI      SoldOut%  Unsold\n" << N;
    for (auto& r : res) {
        bool top = r.x == best.x;
        cout << (top ? G+W : "") << "  " << left << setw(6) << r.x << right
             << setw(8) << r.exact << setw(11) << r.mean << setw(9) << r.sd
             << "   [" << setw(5) << r.lo << ", " << setw(5) << r.hi << "]"
             << setw(8) << r.pOut << "%" << setw(8) << r.unsold << "  " << (top ? "<== BEST" : "") << N << '\n';
    }

    cout << W << "\n  Profit curve\n" << N;
    for (auto& r : res)
        cout << "  " << setw(3) << r.x << " | " << (r.x==best.x ? G : Y)
             << string((size_t)max(0.0, r.mean*2.5), '#') << N << " $" << r.mean << '\n';

    // Paired comparison: best X against the runner-up on identical demands
    auto sorted = res;
    sort(sorted.begin(), sorted.end(), [](const Result& a, const Result& b){ return a.mean > b.mean; });
    int x1 = sorted[0].x, x2 = sorted[1].x;
    double ds = 0, dq = 0;
    for (int r = 0; r < REPS; ++r) {
        double diff = 0;
        for (int k = 0; k < DAYS; ++k) { int d = demand[(size_t)r*DAYS+k]; diff += profit(x1,d) - profit(x2,d); }
        diff /= DAYS; ds += diff; dq += diff*diff;
    }
    double md = ds/REPS, hd = 1.96*sqrt((dq - REPS*md*md)/(REPS-1)/REPS);
    cout << W << "\n  Paired 95% CI of (X=" << x1 << " - X=" << x2 << "): " << N << setprecision(4)
         << "[" << md-hd << ", " << md+hd << "]" << (md-hd > 0 ? "  -> significant" : "  -> not significant")
         << setprecision(2) << '\n';

    // Value of knowing the day type before ordering
    double informed = 0;
    cout << W << "\n  Smart policy (order by day type)\n" << N;
    for (size_t t = 0; t < TYPE.size(); ++t) {
        int bx = DEMAND[0];
        for (int x : DEMAND) if (expectedType(x,t) > expectedType(bx,t)) bx = x;
        informed += TYPE_P[t]*expectedType(bx,t);
        cout << "  " << TYPE[t] << " day -> buy " << bx << "   E[Z]=$" << expectedType(bx,t) << '\n';
    }
    cout << "  Expected $" << informed << "/day  (+$" << informed - expected(best.x) << " over fixed order)\n";

    cout << G << W << "\n  >> DECISION: buy " << best.x << " newspapers/day, expected profit $"
         << best.exact << " per day\n\n" << N;

    ofstream f("results.csv");
    f << "X,Exact,SimMean,StdDev,CI_Low,CI_High,SoldOutPct,AvgUnsold\n" << fixed << setprecision(4);
    for (auto& r : res)
        f << r.x << ',' << r.exact << ',' << r.mean << ',' << r.sd << ',' << r.lo << ',' << r.hi << ',' << r.pOut << ',' << r.unsold << '\n';
}
